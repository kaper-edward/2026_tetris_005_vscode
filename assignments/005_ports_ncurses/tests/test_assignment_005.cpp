#include "LocalGameApp.hpp"
#include "RecordingInput.hpp"
#include "RenderSnapshot.hpp"
#include "ReplayInput.hpp"
#include "TestRenderers.hpp"

#include <cassert>
#include <cstddef>
#include <optional>
#include <queue>
#include <sstream>
#include <type_traits>

using namespace tetris::render;

static_assert(!std::is_copy_constructible_v<IInput>);
static_assert(!std::is_copy_assignable_v<IInput>);
static_assert(!std::is_copy_constructible_v<IRenderer>);
static_assert(!std::is_copy_assignable_v<IRenderer>);
static_assert(!std::is_copy_constructible_v<LocalGameApp>);
static_assert(!std::is_copy_assignable_v<LocalGameApp>);
static_assert(!std::is_move_constructible_v<LocalGameApp>);
static_assert(!std::is_move_assignable_v<LocalGameApp>);

class FakeRenderer final : public IRenderer {
public:
    void render(const RenderSnapshot& snapshot) override {
        last = snapshot;
        ++calls;
    }

    RenderSnapshot last;
    int calls = 0;
};

class FakeInput final : public IInput {
public:
    explicit FakeInput(std::queue<GameAction> actions) : actions_(std::move(actions)) {}

    std::optional<GameAction> pollAction() override {
        if (actions_.empty()) {
            return std::nullopt;
        }
        GameAction action = actions_.front();
        actions_.pop();
        return action;
    }

private:
    std::queue<GameAction> actions_;
};

int main() {
    GameCore core(888);
    RenderSnapshot render = to_render_snapshot(core.snapshot());
    assert(render.next_piece.available);
    assert(render.next_piece.tetromino == core.snapshot().next_tetromino);
    int preview_cells = 0;
    for (const auto& row : render.next_piece.rows) {
        assert(row.size() == RENDER_BLOCK_SIZE);
        for (char cell : row) {
            if (cell == '#') {
                ++preview_cells;
            }
        }
    }
    assert(preview_cells == 4);
    assert(render.score == 0);
    assert(render.level == 1);

    std::queue<GameAction> actions;
    actions.push(GameAction::Left);
    FakeInput input(actions);
    FakeRenderer renderer;
    LocalGameApp app(GameCore(888), renderer, input);
    app.singleTick();

    assert(renderer.calls == 1);
    assert(renderer.last.tick == 1);
    assert(renderer.last.next_piece.available);

    std::queue<GameAction> record_actions;
    record_actions.push(GameAction::Left);
    FakeInput raw_record_input(record_actions);
    RecordingInput recording(raw_record_input);
    recording.advanceTick(10);
    assert(recording.pollAction() == GameAction::Left);
    std::ostringstream out;
    recording.save(out);
    assert(out.str() == "tick action\n10 LEFT\n");

    std::istringstream in(out.str());
    ReplayInput replay(in);
    replay.advanceTick(9);
    assert(!replay.pollAction());
    replay.advanceTick(10);
    assert(replay.pollAction() == GameAction::Left);
    assert(!replay.pollAction());

    NullRenderer null_renderer;
    null_renderer.render(renderer.last);
    CaptureRenderer capture_renderer;
    capture_renderer.render(renderer.last);
    assert(capture_renderer.snapshots().size() == 1);
    assert(capture_renderer.snapshots().front().tick == renderer.last.tick);

    std::queue<GameAction> live_actions;
    live_actions.push(GameAction::Left);
    live_actions.push(GameAction::Right);
    FakeInput live_raw_input(live_actions);
    RecordingInput live_recording(live_raw_input);
    CaptureRenderer live_capture;
    LocalGameApp live_app(GameCore(888), live_capture, live_recording);
    live_app.run(5);

    assert(live_recording.entries().size() == 2);
    assert(live_recording.entries()[0].tick == 1);
    assert(live_recording.entries()[0].action == GameAction::Left);
    assert(live_recording.entries()[1].tick == 2);
    assert(live_recording.entries()[1].action == GameAction::Right);

    std::ostringstream log;
    live_recording.save(log);
    std::istringstream replay_log(log.str());
    ReplayInput replay_recording(replay_log);
    CaptureRenderer replay_capture;
    LocalGameApp replay_app(GameCore(888), replay_capture, replay_recording);
    replay_app.run(5);

    const auto& live_snapshots = live_capture.snapshots();
    const auto& replay_snapshots = replay_capture.snapshots();
    assert(live_snapshots.size() == replay_snapshots.size());
    for (std::size_t i = 0; i < live_snapshots.size(); ++i) {
        assert(live_snapshots[i].tick == replay_snapshots[i].tick);
        assert(live_snapshots[i].board_rows == replay_snapshots[i].board_rows);
        assert(live_snapshots[i].score == replay_snapshots[i].score);
        assert(live_snapshots[i].level == replay_snapshots[i].level);
        assert(live_snapshots[i].lines_cleared == replay_snapshots[i].lines_cleared);
        assert(live_snapshots[i].running == replay_snapshots[i].running);
    }
    return 0;
}

#include "RenderSnapshot.hpp"
#include "tetris.h"

namespace tetris::render {

RenderSnapshot to_render_snapshot(const ::LocalSnapshot& local) {
    // LocalSnapshot은 게임 코어의 계약이고, RenderSnapshot은 렌더링용 계약입니다.
    // 이름이 같은 필드는 그대로 복사하고, next_tetromino는
    // tetromino_block(..., 0)을 이용해 4x4 미리보기 문자열로 풀어 주세요.
    RenderSnapshot render;
    render.tick = local.tick;
    return render;
}

std::string render_snapshot_to_text(const RenderSnapshot&) {
    // case_runner는 문자열을 정확히 비교하므로 필드 순서를 고정해야 합니다.
    // std::ostringstream를 사용해 다음 순서로 출력하세요:
    // tick/running/score/level/lines/(status가 있으면 status), next_available,
    // next, "board" + 20행, 마지막으로 "next_preview" + 4행.
    return "";
}

}  // namespace tetris::render

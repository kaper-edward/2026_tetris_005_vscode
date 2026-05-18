# 제공 파일 / 학생 작성 파일

## 학생이 수정하는 파일

과제 005의 VPL 제출 대상은 아래 두 파일입니다.

| 파일 | 역할 |
|---|---|
| `assignments/005_ports_ncurses/app/RenderSnapshot.cpp` | `LocalSnapshot`을 화면용 `RenderSnapshot`으로 변환하고 텍스트 직렬화 |
| `assignments/005_ports_ncurses/app/LocalGameApp.cpp` | `IInput` → `GameCore` → `IRenderer` 순서의 local game loop 구현 |

## 제공 파일

아래 파일은 읽고 이해하되, 과제 제출을 위해 수정하지 않습니다.

| 경로 | 내용 |
|---|---|
| `tetris.h`, `tetris.cpp`, `GameAction.hpp` | 004까지 완성된 게임 코어 |
| `ports/` | 입력/렌더링 포트와 기록/리플레이 보조 타입 |
| `adapters/ncurses/` | 터미널 입력/렌더러 |
| `adapters/sfml/` | SFML 입력/렌더러 |
| `main.cpp` | VPL-style case runner |
| `main_ncurses.cpp` | ncurses 앱 entrypoint |
| `main_sfml.cpp` | SFML 앱 entrypoint |
| `tests/`, `cases/` | 로컬 회귀 테스트와 VPL 동등 case |
| `CMakeLists.txt`, `CMakePresets.json`, `.vscode/` | 빌드/IDE 설정 |

## 무결성 확인

제공 파일을 실수로 수정했는지 확인하려면:

```bash
bash scripts/verify_manifest.sh
```

`student` role 파일은 검사에서 제외됩니다. 나머지 파일이 `DIRTY`로 나오면 제공 파일을 수정한 것입니다.

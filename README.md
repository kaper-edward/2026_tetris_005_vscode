# 2026 C++ Tetris 005 VSCode Starter

PNU C++ 2026 테트리스 과제 005, **Ports And LocalGameApp** 전용 VSCode/CMake 프로젝트입니다.

이 저장소의 목표는 환경 설정 시간을 줄이고, 학생이 `IInput` / `IRenderer` 포트와 `LocalGameApp` 구조에 집중하도록 하는 것입니다. VPL 제출 대상은 두 파일뿐입니다.

- `assignments/005_ports_ncurses/app/RenderSnapshot.cpp`
- `assignments/005_ports_ncurses/app/LocalGameApp.cpp`

ncurses와 SFML 입력/렌더러는 제공 코드입니다. 위 두 파일을 구현하면 같은 게임 코드를 터미널 ncurses 화면 또는 SFML 창에 연결해 직접 플레이할 수 있습니다.

## Quick Start

```bash
git clone https://github.com/kaper-edward/2026_tetris_005_vscode.git
cd 2026_tetris_005_vscode
code .
```

VSCode에서 CMake Tools 확장이 `default` preset으로 자동 configure합니다.

```bash
cmake --preset default
cmake --build build/default
ctest --test-dir build/default --output-on-failure
bash scripts/self_test.sh
```

`ctest`는 repo 구성, case 파일 존재, case runner 기본 동작을 확인하는 smoke test입니다. 초기 skeleton 상태에서도 통과해야 합니다.
`scripts/self_test.sh`는 `cases/vpl_evaluate.cases`의 VPL-style regression을 실행합니다. 초기 skeleton 상태에서는 실패하는 것이 정상이고, 두 학생 파일을 완성한 뒤 PASS가 나와야 합니다.

## Build Presets

| Preset | 용도 |
|---|---|
| `default` | VPL과 같은 콘솔 case runner 빌드 |
| `default-windows-msys2` | Windows MSYS2 UCRT64 기본 빌드 |
| `ncurses` | `tetris005_ncurses` 터미널 게임 앱까지 빌드 |
| `sfml` | `tetris005_sfml_app` SFML 게임 앱까지 빌드 |
| `sfml-sdk` | `SFML_ROOT`가 가리키는 prebuilt SFML SDK 사용 |
| `all` | ncurses + SFML 앱을 모두 빌드 |

```bash
cmake --preset ncurses
cmake --build build/ncurses --target tetris005_ncurses

cmake --preset sfml
cmake --build build/sfml --target tetris005_sfml_app
```

`sfml` preset은 system SFML 3.x가 있으면 먼저 사용하고, 없으면 SFML 3.1.0 source를 GitHub에서 받아 빌드합니다. 005에서는 SFML Graphics/Window/System만 사용하므로 SFML Network 관련 MbedTLS/Libssh2 의존성은 필요하지 않습니다.

각 preset 빌드 후 아래처럼 smoke test를 실행할 수 있습니다.

```bash
ctest --test-dir build/default --output-on-failure
ctest --test-dir build/ncurses --output-on-failure
ctest --test-dir build/sfml --output-on-failure
```

## Platform Setup

- Linux: [docs/platform_setup_linux.md](docs/platform_setup_linux.md)
- macOS: [docs/platform_setup_macos.md](docs/platform_setup_macos.md)
- Windows MSYS2 UCRT64: [docs/platform_setup_windows_msys2.md](docs/platform_setup_windows_msys2.md)
- 문제 해결: [docs/troubleshooting.md](docs/troubleshooting.md)

## Repository Layout

```text
.
├── CMakeLists.txt
├── CMakePresets.json
├── .vscode/
├── cmake/SfmlSetup.cmake
├── docs/
├── scripts/
└── assignments/005_ports_ncurses/
    ├── app/                 # 학생 구현 파일 2개
    ├── ports/               # IInput / IRenderer 관련 포트
    ├── adapters/ncurses/    # 제공 ncurses 입력/렌더러
    ├── adapters/sfml/       # 제공 SFML 입력/렌더러
    ├── tests/
    ├── cases/
    ├── main.cpp             # VPL-style case runner
    ├── main_ncurses.cpp     # ncurses app entrypoint
    └── main_sfml.cpp        # SFML app entrypoint
```

## What To Edit

수정할 파일은 [docs/provided_files.md](docs/provided_files.md)에 정리되어 있습니다. 제공 파일을 실수로 바꿨는지는 아래 명령으로 확인할 수 있습니다.

```bash
bash scripts/verify_manifest.sh
```

## License

Code and documents are distributed under the [MIT License](LICENSE). Third-party notices are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

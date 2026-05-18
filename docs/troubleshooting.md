# Troubleshooting

## `cmake --preset sfml` 이 오래 걸림

system SFML 3.x를 찾지 못하면 CMake가 SFML 3.1.0 source를 GitHub에서 받아 빌드합니다. 첫 configure/build는 오래 걸릴 수 있습니다. 중간에 취소했다면 build 디렉터리를 지우고 다시 시작하세요.

```bash
rm -rf build/sfml
cmake --preset sfml
```

## Linux에서 `FreeType`, `X11`, `UDev` 관련 에러

```bash
sudo apt install -y libfreetype-dev libxrandr-dev libxcursor-dev \
                    libudev-dev libgl-dev libxi-dev libx11-dev
rm -rf build/sfml
cmake --preset sfml
```

## MbedTLS 또는 Libssh2 에러

이 005 전용 repo는 SFML Network를 사용하지 않습니다. `sfml` preset에서 MbedTLS/Libssh2가 필요하다는 메시지가 나오면 오래된 build 디렉터리나 다른 repo의 preset을 사용 중일 가능성이 큽니다.

```bash
rm -rf build/sfml build/all
cmake --preset sfml
```

## Windows에서 `g++` 또는 `cmake`를 찾지 못함

MSYS2 UCRT64 터미널에서 실행하거나, `C:\msys64\ucrt64\bin`이 PATH 앞쪽에 있는지 확인하세요.

## ncurses 앱 화면이 디버거에서 깨짐

`tetris005_ncurses`는 외부 터미널에서 직접 실행하는 것을 권장합니다. 로직 디버깅은 `case_runner_005`로 진행하세요.

## self-test가 실패함

초기 skeleton 상태에서는 정상입니다. 아래 두 파일을 완성한 뒤 다시 실행하세요.

```text
assignments/005_ports_ncurses/app/RenderSnapshot.cpp
assignments/005_ports_ncurses/app/LocalGameApp.cpp
```

`ctest --test-dir build/<preset> --output-on-failure`는 full regression이 아니라 repo smoke test입니다. 이 테스트가 실패하면 빌드 설정, case 파일, 또는 case runner 기본 동작을 먼저 확인해야 합니다.

## SFML 앱이 폰트를 찾지 못함

SFML 앱은 `TETRIS005_FONT` 환경변수를 먼저 확인하고, Linux/macOS/Windows의 일반 시스템 폰트 후보를 순서대로 찾습니다. 그래도 exit 2가 나오면 직접 `.ttf` 파일을 지정하세요.

```bash
export TETRIS005_FONT="/System/Library/Fonts/Supplemental/Arial.ttf"
./build/sfml/assignments/005_ports_ncurses/tetris005_sfml_app
```

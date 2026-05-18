# macOS Setup

## 필수 도구

1. Xcode Command Line Tools 설치

```bash
xcode-select --install
```

2. Homebrew CMake 설치

```bash
brew install cmake
```

## SFML 선택 빌드

가장 단순한 경로는 CMake가 SFML 3.1.0 source를 자동으로 받아 빌드하게 두는 것입니다.

```bash
cmake --preset sfml
cmake --build build/sfml --target tetris005_sfml_app
```

공식 precompiled SDK를 쓰려면 `SFML_ROOT`를 지정하고 `sfml-sdk` preset을 사용합니다.

```bash
export SFML_ROOT="$HOME/dev/sfml/SFML-3.0.2"
cmake --preset sfml-sdk
cmake --build build/sfml-sdk --target tetris005_sfml_app
```

005는 SFML Network를 사용하지 않으므로 MbedTLS/Libssh2 설치가 필요하지 않습니다.

SFML 앱은 실행 시 macOS 기본 폰트 후보를 자동으로 찾습니다. 별도 폰트를 쓰려면:

```bash
export TETRIS005_FONT="/System/Library/Fonts/Supplemental/Arial.ttf"
./build/sfml-sdk/assignments/005_ports_ncurses/tetris005_sfml_app
```

## 검증

```bash
cmake --preset default
cmake --build build/default
bash scripts/self_test.sh
```

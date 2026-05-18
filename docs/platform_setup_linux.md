# Linux Setup

Ubuntu 22.04+ 기준입니다.

## 필수 도구

```bash
sudo apt update
sudo apt install -y build-essential cmake gdb pkg-config
```

CMake 3.28 이상이 필요합니다.

```bash
cmake --version
```

## ncurses 선택 빌드

```bash
sudo apt install -y libncurses-dev
cmake --preset ncurses
cmake --build build/ncurses --target tetris005_ncurses
```

## SFML 선택 빌드

005 SFML 앱은 SFML Graphics/Window/System만 사용합니다. SFML Network는 사용하지 않습니다.

SFML 3.x system package가 있으면 CMake가 그대로 사용합니다. 없으면 CMake가 SFML 3.1.0 source를 받아 빌드합니다.

```bash
sudo apt install -y libfreetype-dev libxrandr-dev libxcursor-dev \
                    libudev-dev libgl-dev libxi-dev libx11-dev

cmake --preset sfml
cmake --build build/sfml --target tetris005_sfml_app
```

005는 네트워크 기능을 사용하지 않으므로 `libmbedtls-dev`, `libssh2-1-dev`는 필요하지 않습니다.

## 검증

```bash
cmake --preset default
cmake --build build/default
bash scripts/self_test.sh
```

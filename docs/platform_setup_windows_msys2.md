# Windows Setup — MSYS2 UCRT64

Windows 기준 권장 환경은 MSYS2 UCRT64입니다.

## 설치

MSYS2 설치 후 **UCRT64** 터미널을 열고:

```bash
pacman -Syu
pacman -S mingw-w64-ucrt-x86_64-gcc \
          mingw-w64-ucrt-x86_64-cmake \
          mingw-w64-ucrt-x86_64-ninja \
          mingw-w64-ucrt-x86_64-gdb \
          mingw-w64-ucrt-x86_64-ncurses \
          mingw-w64-ucrt-x86_64-sfml
```

VSCode도 UCRT64 터미널에서 실행하면 PATH 문제가 줄어듭니다.

```bash
cd /c/Users/<you>/path/to/2026_tetris_005_vscode
code .
```

## 빌드

```bash
cmake --preset default-windows-msys2
cmake --build build/default-windows-msys2
```

SFML 앱:

```bash
cmake --preset sfml
cmake --build build/sfml --target tetris005_sfml_app
```

ncurses 앱:

```bash
cmake --preset ncurses
cmake --build build/ncurses --target tetris005_ncurses
```

005는 SFML Network를 사용하지 않습니다. SFML 3.1.x source build에서 문제가 생기면 먼저 MSYS2 UCRT64의 prebuilt `mingw-w64-ucrt-x86_64-sfml` 패키지를 사용하는 경로를 권장합니다.

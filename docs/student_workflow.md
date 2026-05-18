# 학생 워크플로우

## 1. 열기

```bash
git clone https://github.com/kaper-edward/2026_tetris_005_vscode.git
cd 2026_tetris_005_vscode
code .
```

VSCode가 `default` preset으로 configure합니다. 하단 상태바에서 CMake preset과 build target을 선택할 수 있습니다.

## 2. 구현

아래 두 파일만 구현합니다.

```text
assignments/005_ports_ncurses/app/RenderSnapshot.cpp
assignments/005_ports_ncurses/app/LocalGameApp.cpp
```

작업 순서:

1. `RenderSnapshot.cpp`의 변환/직렬화 함수를 완성합니다.
2. `LocalGameApp.cpp`의 `singleTick()`과 `run()`을 완성합니다.
3. `cmake --build build/default`로 컴파일합니다.
4. `ctest --test-dir build/default --output-on-failure`로 repo smoke test를 확인합니다.
5. `bash scripts/self_test.sh`로 VPL-style case를 확인합니다.
6. PASS 후 VPL에 두 파일만 제출합니다.

`ctest`는 case 파일이 들어 있고 case runner가 최소 동작하는지 보는 smoke test입니다. skeleton 상태에서도 통과해야 합니다.
`self_test.sh`는 실제 VPL-style regression이므로 skeleton 상태에서는 실패하고, 두 학생 파일을 구현한 뒤 통과해야 합니다.

## 3. 직접 플레이

터미널 ncurses 앱:

```bash
cmake --preset ncurses
cmake --build build/ncurses --target tetris005_ncurses
./build/ncurses/assignments/005_ports_ncurses/tetris005_ncurses
```

SFML 앱:

```bash
cmake --preset sfml
cmake --build build/sfml --target tetris005_sfml_app
./build/sfml/assignments/005_ports_ncurses/tetris005_sfml_app
```

`LocalGameApp`은 `IInput`/`IRenderer` 인터페이스만 사용합니다. 그래서 같은 구현을 case runner, ncurses 앱, SFML 앱에 그대로 연결할 수 있습니다.

## 4. 디버깅

- `case_runner_005`: 로직 디버깅에 사용합니다.
- `tetris005_ncurses`: 외부 터미널에서 실행하는 것을 권장합니다.
- `tetris005_sfml_app`: 그래픽 창이 필요합니다.

VSCode에서 F5를 누르면 현재 CMake launch target을 디버깅합니다.

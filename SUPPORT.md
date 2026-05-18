# Support

## 1. 자기 진단 먼저

질문 전에 다음을 확인하세요:

```bash
bash scripts/verify_manifest.sh    # 제공 파일이 손상되지 않았는지
bash scripts/self_test.sh          # 본인 코드의 case 회귀 결과
```

`verify_manifest` 가 실패하면 제공 파일이 변경됐거나 누락된 상태입니다 — `git status` 로 확인하고, 필요하면 `git checkout assignments/<NNN>/<file>` 로 원복.

## 2. 질문 채널

- **VPL 채점 관련**: PLATO LMS 의 해당 실습 페이지 Q&A.
- **빌드/환경 문제 (CMake, ncurses, SFML, MSYS2)**: 강의 채널 (e.g., 슬랙/디스코드 #env-help).
- **C++ 언어/표준 라이브러리 질문**: 강의 채널 #cpp-help.
- **본 저장소 내용 오류 (오타, 누락 파일, 잘못된 case)**: GitHub Issue 또는 강의자에게 직접.

## 3. 질문 작성 팁 (응답 속도가 빨라집니다)

이 정보를 함께 보내주세요:

- 운영체제 + 컴파일러 (예: Ubuntu 22.04, g++ 13.2)
- CMake preset 이름 (예: `default`, `ncurses`, `sfml`)
- `bash scripts/verify_manifest.sh` 출력 — *PASS 인지*
- `cmake --build build/<preset> 2>&1 | tail -20` 의 마지막 에러
- `bash scripts/self_test.sh --target case_runner_<NNN> 2>&1 | tail -20` 의 fail 한 case 한 개 (input/expected/actual)
- 본인이 시도한 가설 한 줄

## 4. 강의자 직접 연락

긴급한 운영 문제 (예: 학기 중 lab repo 가 깨져서 학생 다수가 빌드 불가) 만 직접 메일/메신저:

- email: `pnu.ktraining.edward@gmail.com`

학생 개별 디버깅 질문은 위 채널을 사용해 주세요. 답이 다른 학생에게도 도움이 됩니다.

## 5. 알려진 이슈

- **SFML 첫 빌드 5~10 분, ~1.5 GB**: 정상입니다. `docs/troubleshooting.md` 참고.
- **Windows MSYS2 PATH 충돌**: `docs/platform_setup_windows_msys2.md` 의 PATH 정리 항목 참고.
- **ncurses TUI 가 디버거에서 깨짐**: 디버거 대신 외부 터미널 직접 실행. `case_runner` 로 로직 디버깅.

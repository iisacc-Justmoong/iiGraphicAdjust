# Build and test resources

The C++23 module and test executables use `build/`. The package stage used by
an existing Dreamscapes cache is retained under `resources/dependencies/stage`;
Unix builds recreate a guarded `build/stage` link when that stage exists.
Existing data, links pointing elsewhere and resources escaping the project are
not replaced.

License and installed-consumer checks use unique `resources/.t` workspaces.
The checks redirect CMake's installation manifest rather than overwriting the
project's manifest and reject unsafe absolute or escaping install paths. The
consumer compiles in a temporary `build/.graphic-consumer-*` directory; normal
completion and test failure remove both owned locations. A forced termination
can leave its workspace for review. `iiGraphicAdjust.objects.installed_build`
checks the installed consumer's compilation without running it; the original
`iiGraphicAdjust.objects.installed_package` also executes its tests when
explicitly selected. Prior user-authored probes and potentially
private data are retained under `resources/.recovery/graphic-history-20261031`.

iiSDKBuilder가 `build/` 아래의 키트별 하위 디렉터리에서 구성한 경우에도
동일한 설치 검사를 사용한다. 확인된 빌드 경로는 프로젝트 `build/` 안에 있어야
하며 빌드 루트와 대상 디렉터리가 심볼릭 링크이거나 경로가 밖으로 벗어나면
검사를 거부한다.

---
수정: Codex (GPT-6) · 2026-12-09 23:32 KST · 키트별 빌드 경로의 설치 검사 계약 추가

## 작성·변경 기록

- 변경: Codex | 2026-12-09T23:32:00+09:00 | 키트별 빌드 경로의 설치 검사 계약 추가.

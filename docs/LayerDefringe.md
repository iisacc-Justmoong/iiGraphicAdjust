# 레이어 가장자리 Defringe 계약

상태: iiGraphicAdjust C++·Python API에 구현했다. [Photoshop의 Defringe](https://helpx.adobe.com/photoshop/desktop/make-selections/refine-modify-selections/decrease-fringe-on-selection.html)는 픽셀 폭만 입력받고 선택한 레이어의 가장자리를 정리한다. [Adobe의 설명](https://helpx.adobe.com/photoshop/desktop/make-selections/refine-modify-selections/fringe-pixels-around-a-selection.html)은 더 안쪽 픽셀 색을 이용한다고 설명하며 정확한 계산식은 공개하지 않는다.

이 SDK의 독립 연산은 소유자가 제공한 정규화된 직선 알파 영상, 가장자리 폭과 픽셀 예산을 입력받아 소유된 결과를 반환한다. 8방향 연결의 투명 경계에서 폭 이내인 불투명 또는 반투명 픽셀의 RGB를 같은 연결 영역의 가장 가까운 내부 기준 픽셀 RGB로 바꾼다. 내부 기준은 경계에서 폭보다 멀어야 하며 거리가 같은 경우 행 우선 순서로 결정한다. 기준이 없는 가는 영역은 원본을 유지한다. 알파, 완전히 투명한 픽셀의 숨겨진 색, 처리 폭 밖 색은 변하지 않는다.

폭 0은 정확한 복사이며 잘못된 영상, 범위 밖 폭이나 명시적 예산 초과는 오류를 반환한다. 입력을 수정하거나 보관하지 않으며 파일·전역 상태·스레드를 사용하지 않는다. 호출자가 데이터 수명과 동시 접근을 관리한다. 결과는 Photoshop과 비트 단위 동등성을 주장하지 않는다.

C++와 Python에 같은 계약을 노출한다. 검사는 폭에 따른 색 대체, 알파·숨겨진 색, 별개 영역과 가는 영역, 결정성, 잘못된 입력 및 제한 초과를 확인한다. 애플리케이션은 실제 선택 영역과 부분 범위를 적용하고 한 번의 이력으로 게시한다.

검증: macOS arm64의 iiSDKBuilder 전체 빌드와 217개 헤드리스 자동 검사, 설치 스테이징 소비자 1개 검사가 통과했다. Windows x64와 Linux x86-64는 라이브러리와 검사 실행 파일을 교차 빌드했으며 대상에서 실행하지 않았다.

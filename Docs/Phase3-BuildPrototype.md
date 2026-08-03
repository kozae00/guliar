# Phase 3 Build Prototype

## 현재 구현 상태
- `AGuliarRoomBounds`: 방 경계 액터
- `AGuliarPosePiece`: 서버가 생성하는 복제 조각 액터
- `FGuliarPieceSpawnRequest`: 조각 생성 요청 구조체
- `AGuliarRoundGameMode::HandleSpawnDebugPieceRequest`: Build 단계 전용 서버 생성 검증

## 언리얼 에디터 수동 세팅
한국어 UI 기준

1. `콘텐츠 드로어`에서 `MechaLiar > Maps > L_Game` 더블클릭
2. 상단 `아웃라이너` 빈 곳 우클릭 또는 `액터 배치` 패널에서 `GuliarRoomBounds` 검색
3. `GuliarRoomBounds` 액터를 8개 배치
4. 각 액터를 선택하고 `디테일` 패널에서 `Room Index`를 `0`부터 `7`까지 설정
5. 각 액터 위치를 현재 `PS_Room_00` ~ `PS_Room_07` 근처로 옮김
6. 각 액터의 `Bounds` 박스가 해당 방 영역을 덮도록 스케일 조정
7. `모두 저장`

## 빠른 확인 포인트
- `L_Game` 실행 후 Build 단계에서만 조각 생성 요청이 허용됨
- 잘못된 Phase, 잘못된 스케일, 방 경계 미설정, 개수 초과는 서버가 거부함
- 조각 한도와 스케일 범위는 `프로젝트 설정 > Guliar Project Settings`에서 조정 가능

## 다음 연결 작업
- Blueprint 또는 입력 바인딩에서 `RequestSpawnDebugPiece` 호출
- `PoseId`, `ColorId`, `Transform`을 실제 편집 UI와 연결
- 이후 `이동/회전/크기 변경`, `제출 잠금`, `Undo/Redo` 순서로 확장

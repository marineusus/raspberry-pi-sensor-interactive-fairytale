# 5인치 DSI LCD 직접 출력

브라우저와 웹 서버 없이 C가 `fbi`를 실행하여 `/dev/fb0`에 정지 화면을 표시한다.
기존 HTML 파일은 수정하지 않았다. LCD용 그림은 기존 화면을 800×480 PNG로 내보냈으며,
모카 표정과 한글 대사가 이미지 안에 포함되어 있다. 실행 시 폰트 다운로드는 없다.

## 옮길 파일과 실행

이 폴더의 C/H 파일, Makefile과 **lcd 폴더 전체**를 Pi의 `~/cat_bakery/c/`에 복사한다.
기존 로그와 동화 파일은 지우지 않는다. fbi는 앞서 실습 장치에서 설치하고 그림 표시를 확인했다.

SSH 터미널에서 실행한다. 아래 fbi 종료 명령은 기존에 수동으로 띄운 그림 뷰어를 종료한다.
기존 bakery 프로그램이 실행 중이라면 먼저 그 터미널에서 Ctrl+C로 종료한다.

```sh
cd ~/cat_bakery/c
make bakery_lcd
sudo pkill -x fbi
sudo ./bakery_lcd log08.txt story08.txt
```

pkill에서 아무 출력이 없어도 괜찮다. 로그/동화 이름이 이미 있으면 둘 다 다른 번호로 바꾼다.
LCD는 가상 콘솔 1로 전환된다. 이 버전에는 Chromium과 Python 웹 서버가 필요 없다.
설치된 fbi 위치는 `/usr/bin/fbi`를 사용한다.

## 진행과 종료

- 시작: 노크 안내 그림.
- 노크: 모카 인사 → 약 8초 후 탐색 안내.
- 식탁보: 슬픈 표정과 대사 → 약 3초 후 다시 탐색 안내.
- 자석: 성공 그림, 행동과 완성 동화 저장.
- Func 1: 마무리 그림, 행동과 완성 동화 저장.
- 두 엔딩 모두 약 7초 후 가게 외관과 「끝」 그림을 표시한다.
- 끝 화면은 프로그램을 실행한 채로 유지한다. 다음 체험 전 **Ctrl+C**를 누르고,
  `sudo ./bakery_lcd log09.txt story09.txt`처럼 새 파일 이름으로 다시 실행한다.
- 중간에 Ctrl+C를 누르면 정상 엔딩이 아니므로 완성 동화는 저장되지 않는다.

센서 핀과 감지 기준은 기존과 같다: In.C0 노크=0, In.C1 밝음=0, In.C2 자석=1.
각 입력의 50ms 안정화와 자유 탐색 순서도 유지된다.

## 코드와 정지 화면

`Display.c`가 화면 출력만 담당한다. main.c는 초기화, 출력 상태 확인, 엔딩 유지 함수를 호출하고,
Record.c의 Show()는 기존 상태 파일 저장 후 DisplayScene()을 호출한다.
LCD_OUTPUT은 Makefile의 bakery_lcd 대상에만 적용된다. 기존 `make`/`./bakery`는 웹 연동 버전 그대로다.

| 그림 | 상황 |
|---|---|
| wait.png | 시작·노크 대기 |
| intro.png | 입장 인사 |
| search.png | 탐색 안내 |
| sad.png | 식탁보 반응 |
| search_again.png | 식탁보 반응 후 탐색 안내 |
| success.png | 별빵 발견 |
| finish.png | Func 1 마무리 |
| end_success.png | 성공 끝 화면 |
| end_finish.png | 미발견 끝 화면 |

대사가 이미지를 구성하므로, C 대사를 바꾸면 대응하는 PNG도 다시 내보내야 한다.
글자 타이핑, 모카 움직임, 부드러운 전환 효과는 사용하지 않는다.
장면 교체 때는 앞선 fbi 하나를 종료하고 다음 그림의 fbi를 실행한다.
따라서 완전한 무깜빡임이나 즉시 전환을 보장하지 않는다. 시작 실패 확인에 약 100ms가 걸린다.

## 검증 범위와 오류 확인

PC에서 기존 센서/파일 기록 회귀 테스트 28개 통과.
LCD 빌드는 가상 GPIO를 연결하여 ARM64 Linux 대상으로 경고를 오류로 취급하여 컴파일·링크 확인.
정지 화면은 PC에서 렌더링 후 확인했다.
**새 LCD 버전의 실제 센서 연동과 전환 속도는 아직 Pi에서 확인하지 않았다.**

그림이 안 뜨면 SSH에 출력되는 fbi 오류를 확인하고 다음으로 시작 그림만 시험한다.

```sh
sudo fbi -T 1 -d /dev/fb0 -a --noverbose lcd/wait.png
```

fbi 옵션 참고: [Debian fbi 매뉴얼](https://manpages.debian.org/unstable/fbi/fbi.1.en.html).

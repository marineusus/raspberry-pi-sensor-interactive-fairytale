# 5인치 DSI LCD 실행

최종 버전은 JPG 9장을 fbi로 /dev/fb0에 직접 출력합니다. HTML·Chromium·Python 웹 서버는 필요하지 않습니다.
모카 표정과 한글 대사는 800×480 이미지에 포함되어 있습니다.

```sh
cd c
make bakery_lcd
sudo ./bakery_lcd log18.txt story18.txt
```

c 폴더에서 실행하고, 기존 로그·동화와 겹치지 않는 새 파일 이름을 사용합니다.
fbi 실행 파일은 /usr/bin/fbi, 출력 장치는 /dev/fb0을 사용합니다.

| 파일 | 화면 |
|---|---|
| wait.jpg | 노크 대기 |
| intro.jpg | 입장 인사 |
| search.jpg | 탐색 안내 |
| sad.jpg | 식탁보 반응 |
| search_again.jpg | 식탁보 반응 후 탐색 안내 |
| success.jpg | 별빵 발견 |
| finish.jpg | 미발견 마무리 |
| end_success.jpg | 성공 끝 그림 |
| end_finish.jpg | 미발견 끝 그림 |

노크 인사 8초, 식탁보 반응 3초 동안에도 C는 센서 입력을 확인합니다.
발견 또는 Func 1 마무리 시 동화가 저장되고, 인사 5초 뒤 끝 그림을 표시한 다음 C가 종료됩니다.
끝 그림은 별도 fbi 세션에서 유지하며 다음 실행에서 기존 뷰어를 정리합니다.
진행 중 장면 전환에서도 기존 fbi를 정리하고 새 그림을 엽니다. 정상 종료 코드 0은 오류로 처리하지 않습니다.

정지 JPG 방식이므로 HTML 애니메이션이나 글자 타이핑 효과는 실행하지 않습니다.
C 대사와 이미지는 별개이므로 화면 문구를 바꾸려면 해당 JPG도 갱신해야 합니다.

개별 출력 확인:

```sh
sudo fbi -T 1 -d /dev/fb0 -a --noverbose lcd/wait.jpg
```

정상 종료는 Func 1을 사용합니다. Ctrl+C 강제 종료 시 완성 동화가 없을 수 있습니다.
세부 연결과 저장 파일은 [C 프로그램 안내](README.md), 실제 결과는 [Pi 예시](../examples/real_pi/)를 참고하세요.
이번 정리 검증은 PC의 가상 입력 28개 시험 및 ARM64 소스 컴파일이며 실제 Pi 재시험과는 구분합니다.

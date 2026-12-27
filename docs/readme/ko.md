[English](../../README.md) · **한국어** · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

# 3DS KOR Feature Unlock

한국판 3DS에는 테마, 배지, 닌텐도 네트워크 ID, Miiverse가 없습니다. 이 앱은 본체에서 바로 이 기능들을 한국어로 켜 줍니다.

**[단계별 설명서](../tutorial/ko.md)**: 설치하고 쓰는 방법을 그림과 함께 설명합니다. 앱 화면은 한국어와 영어로 나옵니다.

| 첫 화면 | 완료 |
|---|---|
| ![Main page](../images/main-ko.png) | ![Done](../images/done-ko.png) |

실제 한국판 3DS에서 찍은 화면입니다. ID와 닉네임은 가렸습니다.

| HOME 메뉴의 Miiverse | 테마와 배지 설정 | Miiverse 시작 화면 |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **본체 설정의 NNID 버튼** | **NNID 설정** | **Miiverse 커뮤니티** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **[Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS)나 다른 HOME 메뉴 개조, 테마 패치를 먼저 제거하세요.** 같은 폴더(`luma/titles/000400300000A902`)를 쓰기 때문에 충돌해서 HOME 메뉴가 켜지지 않을 수 있습니다. [그 프로젝트의 제거 안내](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-)를 따르세요. 예전에 CIA로 설치한 적이 있어도 마찬가지입니다.

> [!IMPORTANT]
> **한국판 본체에서는 새 ID를 만들 수 없습니다.** 실제 본체에서 해 보니 022-5432와 022-2402 오류가 났습니다. 먼저 [pretendo.network](https://pretendo.network/account/register)에서 Pretendo 계정을 만들고, 본체에서는 그 계정을 연결하세요.

> [!NOTE]
> **처음 한 번은 GodMode9가 필요합니다.** 실제 본체에서는 앱이 HOME 메뉴 같은 다른 시스템 앱의 파일을 읽을 수 없습니다. 그래서 앱은 두 단계로 시작합니다. **1단계: 시스템 앱 받기**(NNID와 Miiverse용)와, 함께 들어 있는 스크립트로 파일을 복사하는 방법을 보여 주는 **2단계: GodMode9**입니다. 스크립트는 본체 메모리를 읽기만 하고 복사본은 SD 카드에 씁니다. 이 순서대로 하면 GodMode9는 한 번만 쓰면 됩니다. 자세한 내용은 설명서 4번 항목에 있습니다.

## 할 수 있는 일

- HOME 메뉴의 **테마와 배지**
- 본체 설정 안의 **닌텐도 네트워크 ID 설정**
- HOME 메뉴의 **Miiverse**(그리기 포함). 닌텐도가 아니라 팬들이 운영하는 [Pretendo Network](https://pretendo.network)에 연결합니다
- 필요한 파일은 모두 GodMode9로 한 번 복사해 둔 내 본체의 파일로 본체에서 만듭니다. 빠진 시스템 앱은 닌텐도 공식 업데이트 서버에서 바로 받습니다
- 기능마다 켜기/끄기 버튼이 따로 있습니다: **테마**, **배지**, **NNID · Miiverse**. **모두 켜기**는 세 가지를 한 번에 켭니다
- 버튼 하나로 **모든 패치 삭제**. 다른 개조가 먼저 있었다면 백업 폴더에 보관해 두었다가 되돌려 놓습니다

## 간단한 설치 방법

1. 한국판 펌웨어 11.16.0-42K를 쓰는 **한국판** 본체에 [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 이상과 [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 이상이 있어야 합니다. (SysNAND 또는 Luma3DS의 EmuNAND. 앱과 GodMode9 스크립트는 앱을 마지막으로 실행한 쪽의 NAND를 쓰고, 다른 펌웨어에서는 멈춥니다. 다른 지역판에서 한국판으로 바꾼 본체에서도 될 것으로 보입니다.)
2. 다른 HOME 메뉴 개조를 제거합니다(위의 안내 참고).
3. **Releases**에서 zip을 받아 `3ds`와 `gm9` 폴더를 SD 카드의 맨 위(루트)에 복사합니다.
4. SELECT를 누른 채 전원을 켜고, **Enable game patching**과 **Enable loading external FIRMs and modules**를 켠 뒤 START를 누릅니다.
5. NNID와 Miiverse도 쓰려면 웹사이트에서 Pretendo 계정을 만들고, [Nimbus](https://github.com/PretendoNetwork/nimbus)를 설치해 한 번 실행합니다.
6. Homebrew Launcher에서 **3DS KOR Feature Unlock**을 엽니다. NNID와 Miiverse도 쓰려면 **1단계: 시스템 앱 받기**를 터치합니다. 닌텐도 업데이트 서버에서 최대 32 MB를 받습니다. (미국판 본체 설정도 받지만, NNID 버튼이 나오는 위 화면 배너를 쓰려고 SD 카드에 파일로 저장할 뿐입니다. 설치하지 않으며 복사가 끝나면 그 파일을 지웁니다.) 테마와 배지만 쓸 거라면 이 단계는 건너뜁니다.
7. 본체의 파일을 한 번 복사합니다. START를 누른 채 전원을 켜서 GodMode9를 고르고, HOME을 누른 다음 **Scripts...** › **kor-feature-unlock**을 고릅니다. 끝나면 전원을 끕니다.
8. 앱을 다시 열어 **모두 켜기**를 고르거나, **테마 켜기**, **배지 켜기**, **NNID · Miiverse 켜기** 버튼으로 원하는 기능만 켭니다. 그다음 본체를 다시 시작합니다.

## 바뀌는 것

| 위치 | 내용 | **모든 패치 삭제** 뒤 |
|---|---|---|
| SD 카드, `luma/` | HOME 메뉴, 본체 설정, Miiverse의 패치와 한국어 문구 | 지워지고, 예전 파일이 있었다면 제자리로 돌아옴 |
| SD 카드, `3ds/kor-feature-unlock/source` | GodMode9 스크립트가 만든 본체 파일의 복사본 | 그대로 남음. 원하면 폴더를 지워도 됨 |
| 본체 메모리(NAND), NNID와 Miiverse를 켤 때만 | 미국판 본체의 작은 시스템 앱 최대 7개. 닌텐도가 서명한 원본 그대로 | 그대로 남음. 화면 어디에도 보이지 않으며 해가 없음 |

HOME 메뉴가 켜지지 않으면 SELECT를 누른 채 전원을 켜고, **Enable game patching**을 끈 뒤 START를 누르세요. 본체가 HOME 메뉴까지 가지도 못하면 PC에서 `luma/sysmodules/0004013000008002.ips`를 지우세요.

## 실제로 시험한 환경

| 본체 | 시스템 버전 | Luma3DS | 확인한 것 |
|---|---|---|---|
| 구형 3DS (한국판) | 11.16.0-42K | 13.5 | SysNAND에서 **이 앱 자체로** 확인: 1단계, GodMode9 2.1.1의 복사 단계, **모두 켜기**. 테마, 배지, 만들어 둔 ID를 쓰는 NNID 설정, Miiverse와 그리기(Nimbus 2.2.0, GYTB 1.0 사용). 기능마다 버튼으로 켜고 끄기와 **모든 패치 삭제**도 확인했습니다 |

이 시험 뒤에 앱 화면의 문구를 다듬었습니다. 새 문구는 에뮬레이터에서만 확인했습니다.

**그 밖의 환경은 실제 본체에서 시험하지 않았습니다.** 예를 들면 다음과 같습니다.

- EmuNAND, 다른 지역판에서 한국판으로 바꾼 본체, 그리고 한국판이 아닌 펌웨어에서 멈추는 기능. 이 세 가지는 PC에서 GodMode9 스크립트만 모의 실행해 보았습니다
- New 3DS와 2DS 기종, 다른 버전의 시스템이나 Luma3DS
- 게임 안에서 Miiverse에 글 올리기

SD 카드를 백업하고, 가능하면 NAND도 백업해 두세요. 써 보셨다면 이슈를 열어 결과를 알려 주세요.

## 닌텐도 파일은 들어 있지 않습니다

이 저장소와 배포 파일에는 닌텐도의 프로그램, 그림, 글꼴이 없습니다. (화면 사진은 본체에서 어떻게 보이는지 보여 줄 뿐입니다.) `data/kit.bin`에는 직접 쓴 한국어 문구, 직접 만든 코드 변경 내용, 그리고 본체 파일에서 어느 부분을 복사할지 적은 목록이 들어 있습니다. 원본 파일은 사용하기 전에, 만든 파일은 만든 뒤에 모두 검사합니다. 앱이 만든 파일이나 `3ds/kor-feature-unlock/source`의 복사본을 다른 사람에게 나눠 주거나 이슈에 첨부하지 마세요.

## 작동 원리

한국판 본체에서 왜 이 기능들이 숨겨져 있는지, 각 패치가 무엇을 바꾸는지, 닌텐도의 파일을 넣지 않고 어떻게 파일을 만드는지 설명합니다.

**[작동 원리 읽기](../how-it-works/ko.md)**

## 개발자용

[docs/BUILD.md](../BUILD.md)(영어)를 보세요.

| 폴더 | 내용 |
|---|---|
| `source/` | 앱 |
| `data/` | 파일을 만드는 규칙과 한국어 문구 |
| `gm9/` | 본체의 파일을 복사하는 GodMode9 스크립트. `tools/make_gm9.py`로 만듦 |
| `tools/` | 파일을 만드는 규칙 생성, 배포 파일 묶기 |
| `tests/` | PC에서 실행하는 테스트 |

## 라이선스

[MIT License](../../LICENSE). 라이브러리에는 각각의 라이선스가 있습니다: [THIRD_PARTY.md](../../THIRD_PARTY.md).

비공식 팬 프로젝트입니다. 닌텐도나 Pretendo가 만들거나 지원하지 않습니다. 닌텐도 3DS와 Miiverse는 닌텐도의 상표입니다. 사용에 따른 책임은 본인에게 있으니 꼭 백업해 두세요.

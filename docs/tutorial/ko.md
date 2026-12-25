# 3DS KOR Feature Unlock

**한국어** · [English](en.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

한국판 3DS에는 테마, 배지, 닌텐도 네트워크 ID, Miiverse가 없습니다. 이 앱은 본체에서 바로 이 기능들을 한국어로 켜 줍니다.

![모두 켜기](../images/main-ko.png) ![완료](../images/done-ko.png)

- HOME 메뉴의 **테마와 배지**
- 본체 설정 안의 **닌텐도 네트워크 ID 설정**
- HOME 메뉴의 **Miiverse**(그리기 포함). 닌텐도가 아니라 팬들이 운영하는 Pretendo Network에 연결됩니다
- PC가 필요 없습니다. 내 본체에 있는 파일로 모두 만들고, 본체에 없는 시스템 앱은 닌텐도 공식 업데이트 서버에서 받습니다
- 기능마다 따로 켜고 끄기, 버튼 하나로 모든 패치 삭제

## 1. 준비물

- **한국판** 3DS 또는 2DS. 다른 지역판 본체에서는 앱이 아무것도 바꾸지 않습니다
- **Luma3DS 13 이상**(커스텀 펌웨어). 아직 없다면 먼저 [3ds.hacks.guide](https://3ds.hacks.guide/)를 따라 설치하세요
- **GodMode9**(`luma/payloads` 안). [3ds.hacks.guide](https://3ds.hacks.guide/)를 따라 설치했다면 이미 들어 있습니다
- 최신 시스템 버전(11.16.0-42K)
- SD 카드의 빈 공간 24 MB
- NNID와 Miiverse까지 켜려면: Wi-Fi, 본체 저장 공간 약 36 MB, [Nimbus](https://github.com/PretendoNetwork/nimbus/releases), Pretendo 계정

## 2. 다른 HOME 메뉴 개조를 먼저 제거하기

**[Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS)나 다른 한국판용 테마 패치를 쓰고 있나요? 시작하기 전에 제거하세요.** 그 개조와 이 앱은 같은 폴더 `luma/titles/000400300000A902`를 씁니다. 함께 쓰면 충돌해서 HOME 메뉴가 켜지지 않을 수 있습니다.

1. 그 프로젝트 페이지의 [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) 부분을 엽니다.
2. 보통은 예전에 복사해 넣었던 `luma/titles/000400300000A902` 폴더를 지우면 됩니다.
3. 예전에 CIA로 설치했다면 그 페이지의 CIA 부분을 따라 하세요. 이 경우에는 GodMode9 스크립트로만 원래 HOME 메뉴를 되돌릴 수 있습니다.

제거하는 것을 잊어도 앱이 다른 개조의 파일을 찾아 알려 줍니다. 그대로 계속하면 앱이 그 파일을 `3ds/kor-feature-unlock/backup`으로 옮기고 그 개조를 끕니다. 나중에 **모든 패치 삭제** 버튼을 누르면 그 개조가 다시 돌아옵니다.

![다른 HOME 메뉴 개조를 먼저 제거하기](../images/warning-ko.png)

## 3. 앱 복사와 Luma3DS 설정

1. 본체 전원을 끄고 SD 카드를 PC에 넣습니다. Releases 페이지에서 `3ds-kor-feature-unlock-v1.1.zip`을 받아 압축을 풀고, `3ds` 폴더와 `gm9` 폴더를 SD 카드의 맨 위(루트)에 복사합니다.
2. SD 카드를 본체에 다시 넣고, **SELECT를 누른 채** 전원을 켭니다.
3. Luma3DS 메뉴에서 **Enable game patching**과 **Enable loading external FIRMs and modules**를 켜고 START를 눌러 저장합니다.

## 4. 처음 한 번: 시스템 앱 받기, 그다음 GodMode9

실제 본체에서는 앱이 HOME 메뉴 같은 다른 시스템 앱의 파일을 읽을 수 없습니다. 그래서 GodMode9로 이 파일들을 SD 카드에 한 번 복사해 둡니다. 복사하기 전까지 앱에는 이 항목의 버튼만 보입니다. 아래 순서대로 하면 GodMode9는 한 번만 실행하면 됩니다.

![1단계: 시스템 앱 받기](../images/prep-ko.png)

1. Homebrew Launcher를 열고 **3DS KOR Feature Unlock**을 실행합니다. NNID와 Miiverse도 쓰려면 **1단계: 시스템 앱 받기** 버튼을 터치하고 이어서 **계속**을 터치합니다. 앱이 닌텐도 서버에서 시스템 앱을 최대 32 MB 받아 설치합니다(Wi-Fi 필요). 테마와 배지만 쓸 거라면 이 단계는 건너뛰어도 됩니다.
2. 앱을 닫고 전원을 끕니다. **START를 누른 채** 전원을 켜고, Luma3DS 메뉴에서 **GodMode9**를 고릅니다.
3. **HOME 버튼**을 누르고 **Scripts...**, **kor-feature-unlock**을 차례로 고른 뒤 A로 확인합니다.
4. GodMode9가 SD 카드 쓰기 권한을 물으면 화면에 나온 버튼을 차례로 누릅니다. 이 스크립트에는 본체 메모리(SysNAND) 쓰기 권한이 필요 없습니다. 본체 메모리(SysNAND) 쓰기 권한을 물으면 취소하세요.
5. **Done.** 메시지가 나오면 A를 누릅니다. HOME 버튼을 다시 누르고 **Poweroff system**을 골라 전원을 끕니다.
6. 전원을 켜고 앱을 실행합니다. 이제 5·6번 항목의 버튼이 보입니다.

![처음 한 번: 시스템 앱 받기, 그다음 GodMode9](../images/gm9-ko.png)

스크립트는 본체 메모리를 읽기만 합니다. 읽은 파일은 SD 카드의 `3ds/kor-feature-unlock/source`에 복사본으로 저장하며, 크기는 약 7 MB입니다. 앱은 이 복사본을 하나하나 원본과 같은지 확인한 뒤에 사용합니다.

시스템 앱 받기를 건너뛰었다가 나중에 NNID와 Miiverse를 켜면, 그때 앱이 시스템 앱을 설치하고 스크립트를 한 번 더 실행하라고 안내합니다. 시스템을 업데이트한 뒤에도 스크립트를 다시 실행하세요. 

앱과 스크립트는 한국판 펌웨어에서만 작동합니다. EmuNAND를 쓴다면 스크립트를 실행하기 전에 EmuNAND에서 앱을 한 번 실행하세요. 그러면 스크립트가 EmuNAND에서 복사합니다. 미국판 본체 설정은 본체에 설치하지 않습니다. 앱은 그 배너만 쓰려고 미국판 본체 설정을 SD 카드에 파일로 받아 두며, 복사가 끝나면 그 파일을 지웁니다.

## 5. 테마와 배지 켜기

1. Homebrew Launcher를 열고 **3DS KOR Feature Unlock**을 실행합니다.
2. **테마 켜기** 버튼을 터치하고 **계속**을 터치합니다. 몇 초면 끝납니다. 배지도 **배지 켜기** 버튼으로 똑같이 켭니다.
3. **본체 다시 시작**을 터치합니다.
4. HOME 메뉴 왼쪽 위의 설정을 엽니다. 이제 테마 메뉴가 보입니다.

닌텐도의 테마 상점은 이미 문을 닫았습니다. 테마는 [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases)로, 배지는 [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases)로 직접 넣으세요. GYTB를 쓰려면 닌텐도 네트워크 ID가 연결되어 있어야 합니다.

## 6. NNID와 Miiverse까지 모두 켜기

> **한국판 본체에서는 새 ID를 만들 수 없습니다.** 실제 본체에서 해 보니 022-5432와 022-2402 오류가 났습니다. 계정은 웹사이트 [pretendo.network](https://pretendo.network/account/register)에서 만들고, 본체에서는 그 계정을 연결만 하세요.

1. [pretendo.network](https://pretendo.network/account/register)에서 Pretendo 계정을 만듭니다. 반드시 직접 만들고, 비밀번호는 아무에게도 알려 주지 마세요.
2. [Nimbus](https://github.com/PretendoNetwork/nimbus/releases)를 설치하고 한 번 실행합니다. **Pretendo**를 고르고 끝날 때까지 기다립니다.
3. **3DS KOR Feature Unlock**을 실행해 **모두 켜기** 버튼을 터치하고 **계속**을 터치합니다.
4. 기다립니다. 몇 분 걸립니다. 전원을 끄지 마세요.
5. **본체 다시 시작**을 터치합니다.
6. 본체 설정을 열어 닌텐도 네트워크 ID 버튼을 터치하고, `만들어 둔 ID 등록`을 골라 앞에서 만든 Pretendo 계정을 입력합니다.
7. HOME 메뉴에서 초록색 Miiverse 아이콘을 터치해 Miiverse를 엽니다.

설정 중에 나오는 이용 약관은 Pretendo 서버가 보내 주는 것입니다. English, Español, Français만 있고 한국어판은 아직 없습니다. Nimbus를 업데이트한 뒤 앱에서 NNID · Miiverse를 다시 켜야 한다고 나오면 **모두 켜기** 버튼을 한 번 더 터치하세요. NNID와 Miiverse만 켜려면 **모두 켜기** 대신 **NNID · Miiverse 켜기** 버튼을 터치하세요.

## 7. 기능 끄기와 모든 패치 삭제

이미 켜져 있는 기능의 버튼에는 **끄기**가 나옵니다. 그 버튼을 터치하고 **계속**을 터치한 뒤 본체를 다시 시작하면 그 기능만 꺼집니다. **모든 패치 삭제** 버튼은 모든 기능을 끄고 예전 파일을 제자리로 돌려놓습니다. 닌텐도 서버에서 받은 시스템 앱은 본체에 남지만, 화면에 보이지 않으며 아무 해도 없습니다.

배지를 껐을 때 본체의 NNID가 배지를 받은 NNID와 다르면, HOME 메뉴가 붙여 둔 배지를 모두 떼어 냅니다. 배지 배치를 그대로 두고 싶다면 먼저 Checkpoint로 ExtData `14D1`을 백업하세요.

## 8. 문제가 생겼을 때

**HOME 메뉴가 켜지지 않아요**  
전원을 끕니다. SELECT를 누른 채 전원을 켜고, Enable game patching을 끈 뒤 START를 누르면 원래 HOME 메뉴가 켜집니다. 그다음 앱에서 모든 패치 삭제 버튼을 누르세요.

**HOME 메뉴까지 가지도 못해요**  
SD 카드를 PC에 넣고 `luma/sysmodules/0004013000008002.ips` 파일을 지우세요.

**모두 켰는데 바뀐 것이 없어요**  
3번 항목의 Luma3DS 설정 두 가지가 켜져 있는지 확인하세요. 앱의 위 화면에도 켜졌는지 나옵니다.

**HOME 메뉴가 원본이 아니라고 나와요**  
커스텀 HOME 메뉴가 CIA로 설치되어 있습니다. 2번 항목을 보고 먼저 제거하세요.

**복사한 파일이 원본과 다르다고 나와요**  
GodMode9 스크립트를 다시 실행하세요(4번 항목). 그래도 같은 메시지가 나오면 본체의 시스템 앱이 바뀐 것입니다. 커스텀 HOME 메뉴를 CIA로 설치한 경우가 그렇습니다. 2번 항목을 보세요.

**앱이 순정 한글 글꼴을 받아 두었다고 나와요**  
본체의 한글 글꼴이 바뀌었거나 읽을 수 없는 경우입니다. 앱이 닌텐도 서버에서 순정 글꼴을 SD 카드에 받아 둡니다. 본체의 글꼴은 바꾸지 않습니다. GodMode9 스크립트를 한 번 더 실행하고(4번 항목), 앱에서 같은 버튼을 다시 터치하세요.

**GodMode9에 Not found in this console이라고 나와요**  
먼저 앱을 실행해 **NNID · Miiverse 켜기** 버튼을 터치합니다. 빠진 시스템 앱이 설치됩니다. 그다음 스크립트를 다시 실행하세요.

**서버에서 받지 못했다고 나와요**  
Wi-Fi 연결과 빈 공간을 확인하고 모두 켜기 버튼을 다시 터치하세요. 받지 못한 것부터 이어서 받습니다.

## 9. 실제로 시험한 본체

실제 본체 시험은 아래 환경에서만 했습니다.

| 본체 | 시스템 버전 | Luma3DS | 확인한 것 |
|---|---|---|---|
| 구형 3DS (한국판) | 11.16.0-42K | 13.5 | **이 앱 자체로** GodMode9 복사 단계와 모두 켜기 버튼을 거쳐 확인: 테마, 배지, 만들어 둔 ID를 쓰는 NNID 설정, Miiverse와 그리기. 기능 하나씩 켜기와 끄기, 모든 패치 삭제 버튼도 확인했습니다. EmuNAND는 실제 본체에서 시험하지 못했습니다 |

**그 밖의 환경은 실제 본체에서 시험하지 않았습니다.** 다른 지역판, 기종, 버전은 에뮬레이터나 모의 실행으로만 확인했거나 전혀 확인하지 못했습니다. 먼저 SD 카드를 백업하고, 써 보신 결과를 이슈로 알려 주세요. 1.1 버전에 추가된 자동 복구는 PC에서만 시험했고, 실제 본체에서는 아직 시험하지 않았습니다.

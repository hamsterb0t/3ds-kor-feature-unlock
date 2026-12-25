#include "app.h"

int g_lang;
#define B(id, ko, en) [id] = {ko, en}
static const char *const S[T_N][2] = {
    B(T_SUB, "한국판 3DS에서 막힌 기능을 켭니다", "Turns on the features locked on a Korean 3DS"),
    B(T_REGION_OK, "본체: 한국판", "Console: Korean"),
    B(T_REGION_NO, "한국판 펌웨어가 아닙니다.\n이 앱은 한국판 펌웨어에서만 작동합니다.", "This is not Korean firmware.\nThis app works only on Korean firmware."),
    B(T_HOME_OK, "HOME 메뉴: 지원하는 버전", "HOME Menu: supported version"),
    B(T_HOME_NO, "HOME 메뉴: 지원하지 않는 버전 (본체를 업데이트하세요)", "HOME Menu: version not supported (update the console)"),
    B(T_THEME, "테마", "Themes"),
    B(T_BADGE, "배지", "Badges"),
    B(T_NNID, "NNID · Miiverse", "NNID and Miiverse"),
    B(T_ON, "켜짐", "on"),
    B(T_OFF, "꺼짐", "off"),
    B(T_UNKNOWN, "확인 못 함", "unknown"),
    B(T_AGAIN, "다시 켜기 필요", "turn on again"),
    B(T_NIMBUS, "Nimbus (Pretendo 접속)", "Nimbus (connects to Pretendo)"),
    B(T_THERE, "설치됨", "installed"),
    B(T_MISSING, "설치 안 됨", "not installed"),
    B(T_PATCHING, "Luma3DS: game patching", "Luma3DS: game patching"),
    B(T_MODULES, "Luma3DS: external modules", "Luma3DS: external modules"),
    B(T_FOREIGN, "다른 개조 파일이 있습니다. 함께 쓸 수 없습니다.", "Files of another mod were found. They cannot be used together."),

    B(T_B_ALL, "모두 켜기", "Turn everything on"),
    B(T_B_ON, "켜기", "Turn on"),
    B(T_B_OFF, "끄기", "Turn off"),
    B(T_B_UNDO, "모든 패치 삭제", "Remove all patches"),
    B(T_B_PREP, "1단계: 시스템 앱 받기", "Step 1: Get the system apps"),
    B(T_B_GM9, "2단계: GodMode9 안내", "Step 2: GodMode9"),
    B(T_PREP, "처음 한 번 준비가 필요합니다", "One-time setup needed"),
    B(T_P_DL, "1. 시스템 앱 받기 (NNID · Miiverse용)", "1. Get the system apps (NNID and Miiverse)"),
    B(T_P_GM9, "2. GodMode9로 본체 파일 복사", "2. Copy files with GodMode9"),
    B(T_NEEDED, "필요", "needed"),
    B(T_DONE_SHORT, "완료", "done"),
    B(T_B_LANG, "English", "한국어"),
    B(T_B_EXIT, "나가기", "Exit"),
    B(T_B_GO, "계속", "Continue"),
    B(T_B_CANCEL, "취소", "Cancel"),
    B(T_B_OK, "확인", "OK"),
    B(T_B_REBOOT, "본체 다시 시작", "Restart the console"),

    B(T_Q_ALL,
      "테마, 배지, NNID 설정, Miiverse를 켭니다.\n\n이 본체에 없는 미국판 시스템 앱을 닌텐도 서버에서 받아\n본체에 설치합니다 (최대 32MB, Wi-Fi 필요).\n\n"
      "설치한 시스템 앱은 패치를 삭제해도 본체에 남습니다.\n그대로 두어도 괜찮습니다.",
      "Turns on themes, badges, the NNID settings and Miiverse.\n\nSystem apps of the US console that this one lacks are\ndownloaded from Nintendo's server and installed\n"
      "(up to 32 MB, Wi-Fi needed).\n\nThese system apps stay on the console even when the\npatches are removed. They do no harm."),
    B(T_Q_THEME, "테마를 켭니다.\n\nSD 카드에 파일만 넣습니다. 인터넷은 필요 없습니다.",
      "Turns on themes.\n\nThis only puts files on the SD Card. No internet needed."),
    B(T_Q_BADGE,
      "배지를 켭니다. NNID를 연결하지 않았거나\n다른 NNID로 받은 배지도 쓸 수 있습니다.\n\nSD 카드에 파일만 넣습니다. 인터넷은 필요 없습니다.",
      "Turns on badges. Badges you got with another NNID work\ntoo, even if no NNID is linked to this console.\n\nThis only puts files on the SD Card. No internet needed."),
    B(T_Q_NET,
      "NNID 설정과 Miiverse를 켭니다.\n\n이 본체에 없는 미국판 시스템 앱을 닌텐도 서버에서 받아\n본체에 설치합니다 (최대 32MB, Wi-Fi 필요).\n\n"
      "설치한 시스템 앱은 패치를 삭제해도 본체에 남습니다.\n그대로 두어도 괜찮습니다.",
      "Turns on the NNID settings and Miiverse.\n\nSystem apps of the US console that this one lacks are\ndownloaded from Nintendo's server and installed\n"
      "(up to 32 MB, Wi-Fi needed).\n\nThese system apps stay on the console even when the\npatches are removed. They do no harm."),
    B(T_Q_OFF, "%s 기능을 끕니다.\n\n이 기능의 파일만 SD 카드에서 뺍니다.\n다른 기능은 그대로 둡니다.",
      "Turns off: %s\n\nOnly the files of this feature are removed from the SD Card.\nThe other features stay as they are."),
    B(T_Q_OFF_NET, "%s 기능을 끕니다.\n\n이 기능의 파일만 SD 카드에서 뺍니다.\n다른 기능은 그대로 둡니다.\n\n설치한 시스템 앱은 본체에 남습니다.",
      "Turns off: %s\n\nOnly the files of this feature are removed from the SD Card.\nThe other features stay as they are.\n\nThe installed system apps stay on the console."),
    B(T_Q_UNDO, "이 앱이 SD 카드에 넣은 파일을 모두 빼고,\n예전 파일이 있었으면 제자리에 돌려놓습니다.", "Removes all files this app put on the SD Card and\nputs your earlier files back if there were any."),
    B(T_Q_FOREIGN,
      "같은 자리를 쓰는 다른 개조 파일이 있습니다.\n예: Coool Custom Homemenu, 다른 테마 패치\n함께 쓰면 충돌해서 HOME 메뉴가 멈출 수 있습니다.\n\n"
      "그 개조의 안내에 따라 먼저 제거하는 것이 가장 좋습니다.\n\n[계속]을 누르면 그 파일을 백업 폴더로 옮기고 켭니다.\n그 개조는 꺼집니다. [모든 패치 삭제]를 하면 돌아옵니다.",
      "Files of another mod are in the same place, for example\nCoool Custom Homemenu or another theme patch. They\nconflict with this app and can freeze the HOME Menu.\n\n"
      "It is best to remove that mod first with its own guide.\n\n[Continue] moves its files to the backup folder, which\nturns that mod off. [Remove all patches] brings it back."),
    B(T_NEED_NIMBUS,
      "Nimbus가 없습니다.\n\nNimbus를 설치하고 한 번 실행한 뒤 다시 하세요.\ngithub.com/PretendoNetwork/nimbus\n\n테마와 배지만 켤 때는 필요 없습니다.",
      "Nimbus is not installed.\n\nInstall Nimbus, start it once and try again.\ngithub.com/PretendoNetwork/nimbus\n\nThemes and badges do not need it."),
    B(T_NOTHING, "삭제할 패치가 없습니다.", "There are no patches to remove."),

    B(T_W_CHECK, "본체를 확인하는 중", "Checking the console"),
    B(T_W_CONNECT, "인터넷에 연결하는 중", "Connecting to the Internet"),
    B(T_W_DOWNLOAD, "닌텐도 서버에서 받아 설치하는 중 (%d/%d)", "Downloading and installing (%d of %d)"),
    B(T_W_DL_DETAIL, "이 파일: %s / %s MB (%d%%)\n전체: %s / %s MB · %lu KB/s\n남은 시간: %s",
      "This file: %s of %s MB (%d%%)\nTotal: %s of %s MB · %lu KB/s\nTime left: %s"),
    B(T_W_MIN, "약 %lu분 %lu초", "about %lu min %lu s"),
    B(T_W_SEC, "약 %lu초", "about %lu s"),
    B(T_W_ETA, "계산 중", "calculating"),
    B(T_W_FILES, "한국어 파일을 만드는 중", "Making the Korean files"),
    B(T_W_FONT, "한글 글꼴을 만드는 중", "Making the Korean font"),
    B(T_W_SWAP, "파일을 제자리에 넣는 중", "Putting the files in place"),
    B(T_W_UNDO, "패치를 삭제하는 중", "Removing the patches"),
    B(T_KEEP_ON, "전원을 끄거나 SD 카드를 빼지 마세요.", "Do not turn off the console or remove the SD Card."),

    B(T_DONE_ALL, "모두 켰습니다. 본체를 다시 시작한 뒤 본체 설정의\n닌텐도 네트워크 ID 설정에서 ID를 연결하세요.\n새 ID는 이 본체에서 만들 수 없습니다.\npretendo.network에서 먼저 만드세요.",
      "Everything is on. Restart the console, then link your ID in\nSystem Settings > Nintendo Network ID Settings.\nA new ID cannot be made on this console:\nmake it at pretendo.network first."),
    B(T_Q_PREP,
      "NNID 설정과 Miiverse에 필요한 미국판 시스템 앱을\n닌텐도 서버에서 받아 본체에 설치합니다\n(최대 32MB, Wi-Fi 필요).\n\n"
      "테마와 배지만 쓸 거라면 건너뛰고 2단계로 가도 됩니다.\n\n설치한 시스템 앱은 패치를 삭제해도 본체에 남습니다.",
      "Downloads the US system apps needed for NNID and\nMiiverse from Nintendo's server and installs them\n(up to 32 MB, Wi-Fi needed).\n\n"
      "For themes and badges only, skip this and go to step 2.\n\nThese system apps stay even when the patches are removed."),
    B(T_PREP_OK, "시스템 앱을 설치했습니다.\n\n", "The system apps are installed.\n\n"),
    B(T_GM9_STEPS,
      "이제 GodMode9로 본체 파일을 한 번 복사합니다:\n1. 전원을 끄고, START를 누른 채 켜서 GodMode9 선택\n"
      "2. HOME 버튼 → Scripts... → kor-feature-unlock\n3. Done.이 나오면 A, HOME 버튼 → Poweroff system\n"
      "4. 다시 켜서 이 앱을 실행하면 기능 버튼이 나옵니다",
      "Now copy the console's files once with GodMode9:\n1. Turn off. Hold START, turn on, choose GodMode9\n"
      "2. HOME button > Scripts... > kor-feature-unlock\n3. At Done. press A, then HOME > Poweroff system\n"
      "4. Turn on and start this app: the buttons appear"),
    B(T_GM9_FIRST, "\n\nNNID · Miiverse도 쓰려면 먼저 1단계를 하세요.\n아니면 나중에 GodMode9를 한 번 더 해야 합니다.",
      "\n\nFor NNID and Miiverse do step 1 first. Otherwise\nGodMode9 is needed once more later."),
    B(T_DONE_THEME, "테마를 켰습니다.\n\n본체를 다시 시작하면 HOME 메뉴 설정에\n테마 메뉴가 나타납니다.",
      "Themes are on.\n\nRestart the console. The theme menu then appears in the\nHOME Menu settings."),
    B(T_DONE_BADGE, "배지를 켰습니다.\n\n본체를 다시 시작하세요.", "Badges are on.\n\nRestart the console."),
    B(T_DONE_NET, "NNID 설정과 Miiverse를 켰습니다. 본체를 다시 시작한 뒤\n본체 설정의 닌텐도 네트워크 ID 설정에서 ID를 연결하세요.\n새 ID는 이 본체에서 만들 수 없습니다.\npretendo.network에서 먼저 만드세요.",
      "The NNID settings and Miiverse are on. Restart the console,\nthen link your ID in System Settings >\nNintendo Network ID Settings. A new ID cannot be made\non this console: make it at pretendo.network first."),
    B(T_DONE_OFF, "껐습니다.\n\n본체를 다시 시작하세요.", "It is off.\n\nRestart the console."),
    B(T_DONE_UNDO, "모든 패치를 삭제했습니다.\n\n본체를 다시 시작하세요.", "All patches are removed.\n\nRestart the console."),
    B(T_PUT_BACK, "\n\n이 앱을 쓰기 전에 있던 다른 개조 파일을 되돌려\n놓았습니다. 그 개조의 기능은 켜져 있을 수 있습니다.",
      "\n\nFiles of another mod that was here before this app were\nput back. The features of that mod may be on again."),
    B(T_BADGE_OFF, "\n\n배지: 본체의 NNID가 배지를 받은 NNID와 다르면\nHOME 메뉴가 붙여 둔 배지를 모두 떼어 냅니다.",
      "\n\nBadges: the HOME Menu removes all placed badges if you\ngot them with an NNID other than this console's."),
    B(T_LUMA, "Luma3DS 설정이 꺼져 있어 아직 작동하지 않습니다!\nSELECT를 누른 채 전원을 켜고, 아래를 켠 뒤 START:", "It will not work yet: Luma3DS settings are off!\nHold SELECT while turning on, switch these on, press START:"),

    B(T_E, "끝내지 못했습니다", "Something went wrong"),
    B(T_E_NAND, "본체 저장 공간이 부족합니다 (약 36MB 필요).", "Not enough free space in the console (about 36 MB needed)."),
    B(T_E_SD, "SD 카드에 빈 공간이 부족합니다 (16MB 필요).", "Not enough free space on the SD Card (16 MB needed)."),
    B(T_E_NET, "서버에서 받지 못했습니다.\nWi-Fi를 확인하고 다시 하세요. (%08lX)", "The download failed.\nCheck Wi-Fi and try again. (%08lX)"),
    B(T_E_SERVER, "서버의 파일이 예상과 달라서 설치하지 않았습니다.", "The files on the server are not the expected ones.\nThey were not installed."),
    B(T_E_INSTALL, "시스템 앱을 설치하지 못했습니다. (%08lX)", "A system app could not be installed. (%08lX)"),
    B(T_E_VERSION, "지원하지 않는 버전입니다: %s\n이 본체: %d, 필요한 버전: %d", "This version is not supported: %s\nthis console: %d, needed: %d"),
    B(T_NEED_GM9,
      "이 본체는 앱이 시스템 앱의 파일을 읽지 못하게 합니다.\nGodMode9로 한 번 복사해 주세요:\n"
      "1. 전원을 끄고, START를 누른 채 켜서 GodMode9 선택\n2. HOME 버튼 → Scripts... → kor-feature-unlock\n"
      "3. 끝나면 전원을 끄고, 이 앱에서 같은 버튼 누르기\n(%s)",
      "This console does not let apps read the files of system apps.\nCopy them once with GodMode9:\n"
      "1. Turn off. Hold START, turn on, choose GodMode9\n2. HOME button > Scripts... > kor-feature-unlock\n"
      "3. Turn off, start this app, press the same button\n(%s)"),
    B(T_E_DUMP,
      "SD 카드에 복사한 파일이 원본과 다릅니다:\n%s\n\nGodMode9 스크립트를 다시 실행하세요.\n"
      "그래도 이 안내가 나오면 본체의 시스템 앱이 바뀐 것입니다.\n(예: CIA로 설치한 커스텀 HOME 메뉴)",
      "A copied file on the SD Card differs from the original:\n%s\n\nRun the GodMode9 script again.\n"
      "If this message returns, a system app was replaced\n(such as a custom HOME Menu installed as a CIA)."),
    B(T_E_CHANGED, "본체의 파일이 원본이 아닙니다:\n%s", "A file on the console is not the original:\n%s"),
    B(T_E_HOME, "본체 안의 HOME 메뉴가 원본이 아닙니다.\n\n커스텀 HOME 메뉴를 CIA로 설치했다면\n그 안내에 따라 먼저 제거하세요.",
      "The HOME Menu on this console is not the original.\n\nIf a custom HOME Menu was installed as a CIA, remove it\nfirst by following its own guide."),
    B(T_E_MEM, "메모리가 부족합니다. 앱을 다시 켜고 해 보세요.", "Out of memory. Start the app again."),
    B(T_E_WRITE, "SD 카드에 쓰지 못했습니다:\n%s", "Could not write to the SD Card:\n%s"),
    B(T_E_NIMBUS, "Nimbus의 Miiverse 파일이 손상되었습니다.\nNimbus를 다시 설치하세요.", "Nimbus's Miiverse file is damaged.\nInstall Nimbus again."),
    B(T_E_NIMBUS2, "이 버전의 Nimbus와는 함께 쓸 수 없습니다.\n이 앱의 새 버전이 있는지 확인하세요.", "This version of Nimbus is not supported.\nCheck for a newer version of this app."),
    B(T_E_FONT, "한글 글꼴을 만들지 못했습니다.", "The Korean font could not be made."),
    B(T_E_SWAP, "SD 카드의 폴더를 바꾸지 못했습니다:\n%s\n\n[모든 패치 삭제]를 한 번 하고 다시 시작하세요.", "A folder on the SD Card could not be replaced:\n%s\n\nUse [Remove all patches] once, then start over."),
    B(T_E_KIT, "앱 파일이 손상되었습니다. 다시 받으세요.", "The app is damaged. Download it again."),
    B(T_SAFE, "SD 카드의 기존 설정은 바뀌지 않았습니다.", "The files in use on the SD Card were not changed."),
    B(T_FONT_GM9,
      "본체의 한글 글꼴이 순정이 아니거나 읽을 수 없어서,\n닌텐도 서버에서 순정 글꼴을 SD 카드에 받아 두었습니다.\n본체의 글꼴은 바꾸지 않습니다. 이제 한 번만 하면 됩니다:\n"
      "1. 전원을 끄고, START를 누른 채 켜서 GodMode9 선택\n2. HOME 버튼 → Scripts... → kor-feature-unlock\n"
      "3. 끝나면 전원을 끄고, 이 앱에서 같은 버튼 누르기",
      "The Korean font of this console is not the original or cannot\nbe read. The original one was downloaded to the SD Card.\nThe console's font stays as it is. One step is left:\n"
      "1. Turn off. Hold START, turn on, choose GodMode9\n2. HOME button > Scripts... > kor-feature-unlock\n"
      "3. Turn off, start this app, press the same button"),
    B(T_Q_FONT,
      "본체의 한글 글꼴이 순정이 아닙니다.\n(예: 한일 통합 글꼴을 설치한 본체)\n\n"
      "지금 글꼴 그대로: 지금 글꼴로 NNID · Miiverse용 글꼴을\n만듭니다. 본체의 글꼴은 바꾸지 않습니다.\n\n"
      "순정으로 되돌리기 (시험 기능): 닌텐도 서버에서 순정\n글꼴을 받아 본체에 설치합니다 (Wi-Fi 필요).\n먼저 NAND를 백업하고 충전해 주세요.",
      "The Korean font of this console is not the original one,\nfor example a Korean and Japanese font was installed.\n\n"
      "Keep: makes the font for NNID and Miiverse from it.\nThe console's font is not changed.\n\n"
      "Restore (experimental): downloads Nintendo's own font and\ninstalls it on the console (Wi-Fi needed).\nBack up the NAND and charge the console first."),
    B(T_B_KEEP, "지금 글꼴 그대로", "Keep the current font"),
    B(T_B_RESTORE, "순정 글꼴로 되돌리기", "Restore the original font"),
    B(T_W_RESTORE, "순정 글꼴로 되돌리는 중", "Restoring the original font"),
    B(T_E_RESTORE, "순정 글꼴로 되돌리지 못했습니다. (%08lX)", "The original font could not be restored. (%08lX)"),
    B(T_E_POWER, "배터리가 부족합니다. 충전기를 연결하고 다시 하세요.", "The battery is low. Connect the charger and try again."),
    B(T_E_NAND2, "본체 저장 공간이 부족합니다 (약 5MB 필요).", "Not enough free space in the console (about 5 MB needed)."),
    B(T_RESTORED, "한글 글꼴을 순정으로 되돌렸습니다. (다시 시작하면 적용)", "The original Korean font is back (after a restart)."),
    B(T_LOST, "전원을 끄지 마세요!\n\n본체의 한글 글꼴이 지금 없거나 깨졌습니다. (%08lX)\n글꼴은 이미 받아 두었으니 Wi-Fi는 필요 없습니다.\n아래 버튼을 눌러 다시 설치하세요.",
      "Do NOT turn the power off!\n\nThe Korean font is missing or damaged now. (%08lX)\nThe font is downloaded already: Wi-Fi is not needed.\nPress the button below to install it again."),
    B(T_B_AGAIN, "다시 설치", "Install again"),
    B(T_LUMA_SET, "꺼져 있던 Luma3DS 설정도 켰습니다.", "The Luma3DS settings that were off are now on."),
};
const char *T(int id) { return S[id][g_lang & 1]; }

#include "manager/TextManager.hpp"
#include <stdexcept>

const std::unordered_map<TextId, std::string> TextManager::m_Texts = {
    // System & UI
    { TextId::SYS_GAME_CLEAR, u8"遊戲通關" }, // [main.cpp:97] ゲームクリアー
    { TextId::SYS_THANKS_PLAYING, u8"感謝您的遊玩——" }, // [main.cpp:103] プレイしてくれてありがとー
    { TextId::SYS_EXITING, u8"EXITING..." }, // [main.cpp:4709] EXITING...
    { TextId::SYS_WINDOW_TITLE, u8"しょぼんのアクション (Cat Mario C++ Port)" },
    { TextId::UI_PRESS_ENTER, u8"請按下 Enter 鍵!!" }, // [main.cpp:1126] Enterキーを押せ!!

    // Death/Trap Texts
    { TextId::DEATH_DELICIOUS, u8"喔、好美味!!" }, // [main.cpp:849] お、おいしい!!
    { TextId::DEATH_NO_POISON, u8"雖然沒有毒……" }, // [main.cpp:851] 毒は無いが……
    { TextId::DEATH_STABBED, u8"被刺穿了!!" }, // [main.cpp:853] 刺さった!!
    { TextId::DEATH_SHOULD_NOT_EAT, u8"根本就不該吃的!!" }, // [main.cpp:855, 971] 食べるべきではなかった!!
    { TextId::DEATH_ENDURE, u8"我是個很能忍的男人!!" }, // [main.cpp:857] 俺は耐える男だ!!
    { TextId::DEATH_BODY_BURNING, u8"身體……要燒起來了……" }, // [main.cpp:859] 体が……焼ける……
    { TextId::DEATH_TAMAYA, u8"升空啦——!!" }, // [main.cpp:861] たーまやー!!
    { TextId::DEATH_OWATA, u8"完美地完蛋了" }, // [main.cpp:863] 見事にオワタ
    { TextId::DEATH_LEGS, u8"我的腳，我的腳啊!!" }, // [main.cpp:865] 足が、足がぁ!!
    { TextId::DEATH_LAVA_800, u8"岩漿可是高達攝氏800度!!" }, // [main.cpp:867] 溶岩は摂氏800度!!
    { TextId::DEATH_MERGE_LAVA, u8"好想跟岩漿融為一體……" }, // [main.cpp:869] 溶岩と合体したい……
    { TextId::DEATH_NO, u8"不行!!" }, // [main.cpp:973] だめぇ!!
    { TextId::DEATH_SHAKIN, u8"鏗鏘——" }, // [main.cpp:977] シャキーン

    // Enemy Taunts
    { TextId::TAUNT_YAHOO, u8"Yahoo!!" }, // [main.cpp:888, 905, 922, 940] ヤッフー!!
    { TextId::TAUNT_I_WON, u8"咦？我居然贏了？" }, // [main.cpp:890, 907, 924, 942] え? 俺勝っちゃったの?
    { TextId::TAUNT_DEATH_PLACE, u8"你的葬身之地就在此處！" }, // [main.cpp:892, 909, 944] 貴様の死に場所はここだ!
    { TextId::TAUNT_NEVER_MEET, u8"我們應該不會再見面了吧" }, // [main.cpp:894, 926] 二度と会う事もないだろう
    { TextId::TAUNT_I_AM_STRONGEST, u8"老子，最強!!" }, // [main.cpp:896] 俺、最強!!
    { TextId::TAUNT_COME_YESTERDAY, u8"洗洗睡吧你!!" }, // [main.cpp:898] 一昨日来やがれ!!
    { TextId::TAUNT_NO_RETREAT, u8"真漢子的字典裡沒有後退兩個字!!" }, // [main.cpp:900] 漢に後退の二文字は無い!!
    { TextId::TAUNT_HAHAHA, u8"哈～哈啊!!" }, // [main.cpp:902] ハッハァ!!
    { TextId::TAUNT_KNOW_YOUR_PLACE, u8"真是不自量力……" }, // [main.cpp:911, 928, 946] 身の程知らずが……
    { TextId::TAUNT_CARELESS_DEATH, u8"大意招致死亡" }, // [main.cpp:913, 948] 油断が死を招く
    { TextId::TAUNT_HAPPY_GUY, u8"真是個無可救藥的傢伙" }, // [main.cpp:915, 950] おめでたいやつだ
    { TextId::TAUNT_SHIT, u8"可惡!!" }, // [main.cpp:917, 952] 糞が!!
    { TextId::TAUNT_USELESS, u8"真遺憾呢……" }, // [main.cpp:919, 954] 無念な……
    { TextId::TAUNT_I_WONT_LOSE, u8"我是……不會輸的!!" }, // [main.cpp:930] 僕は……負けない!!
    { TextId::TAUNT_NO_MERCY, u8"我可沒空理你" }, // [main.cpp:932] 貴様に見惚れる暇は無い
    { TextId::TAUNT_DIE_NOW, u8"現在去死，馬上死，連骨頭都給我碎掉吧!!" }, // [main.cpp:935] 今死ね、すぐ死ね、骨まで砕けや!!
    { TextId::TAUNT_MISSION_COMPLETE, u8"任務完成!!" }, // [main.cpp:937] 任務完了!!
    { TextId::TAUNT_IRON_WALL, u8"鐵壁!!因此，無敵!!" }, // [main.cpp:957] 鉄壁!!よって、無敵!!
    { TextId::TAUNT_NO_WEAPON, u8"你以為赤手空拳就能贏得了嗎？" }, // [main.cpp:959] 丸腰で勝てるとでも?
    { TextId::TAUNT_PARRY, u8"招架 (Parry)!!" }, // [main.cpp:961] パリィ!!
    { TextId::TAUNT_REAP_SOWN, u8"自作自受" }, // [main.cpp:963] 自業自得だ
    { TextId::TAUNT_ZZZ, u8"Zzz" }, // [main.cpp:965] Zzz
    { TextId::TAUNT_KUMA, u8"熊、熊啊—" }, // [main.cpp:967] ク、クマー
    { TextId::TAUNT_BORROW_BLOCK, u8"你借走方塊了吧？" }, // [main.cpp:975] ブロックを借りたな?
    { TextId::TAUNT_HADOUKEN, u8"波動砲!!" }, // [main.cpp:980] 波動砲!!
    { TextId::TAUNT_THINK_BETRAYED, u8"你以為自己被背叛了嗎？" }, // [main.cpp:982] 裏切られたとでも思ったか?
    { TextId::TAUNT_POLE_ATTACK, u8"旗桿攻擊!!" }, // [main.cpp:984, 1037] ポールアターック!!
    { TextId::TAUNT_OWATA_ZONE, u8"WELCOME TO OWATA ZONE" }, // [main.cpp:1041] WELCOME TO OWATA ZONE

    // Stage Names
    { TextId::STAGE_1_PLAY, u8"關卡 1　遊玩" }, // [main.cpp:1069] ステージ１　プレイ
    { TextId::STAGE_2_PLAY, u8"關卡 2　遊玩" }, // [main.cpp:1073] ステージ２　プレイ
    { TextId::STAGE_3_PLAY, u8"關卡 3　遊玩" }, // [main.cpp:1075] ステージ３　プレイ
    { TextId::STAGE_4_PLAY, u8"關卡 4　遊玩" }, // [main.cpp:1077] ステージ４　プレイ

    // Hint Blocks
    { TextId::HINT_STAGE1_1, u8"比起第 1 關\n增加了一些特殊的東西\n自己多加小心吧。\n還有，或許會利用到一部分的道具…\n                               ちぃ 留" }, // [main.cpp:10471-10476] ステージ 1 より...
    { TextId::HINT_STAGE1_2, u8"需要？？才行… \n                          m9(^Д^)" }, // [main.cpp:10480-10481] ？？が必要で… m9(^Д^)
    { TextId::HINT_STAGE1_3, u8"雖然金幣其實也沒什麼意義就是了 \n                      (・ω・ )ﾌﾟｲｯ" }, // [main.cpp:10485-10486] 別にコインに意味ないけどね(・ω・ )ﾌﾟｲｯ
    { TextId::HINT_STAGE1_4, u8"前方有隱藏方塊噢 \n請務必注意 !!" }, // [main.cpp:10490-10491] この先に隠しブロックがありまーす\n注意してください !!
    { TextId::HINT_STAGE2_1, u8"這次比起之前稍微降低了難度\n請帶上輕鬆的心情遊玩吧    \n                           ちぃ 留" }, // [main.cpp:10496-10498] 前回よりも難易度を下げましたので...
    { TextId::HINT_STAGE2_2, u8"根據在那裡的神秘傢伙所說\n牠會跟著你一起跳躍。\n   真是可愛呢——。" }, // [main.cpp:10503-10507] そこにいる謎のそーによると...
    { TextId::HINT_STAGE3_1, u8"有把那個敵人帶過來了嗎？     \n沒能帶過來的話，你只好        \n從那個大洞 Let's dive! (跳下去吧!)" }, // [main.cpp:10512-10514] あの敵は連れて来れましたか？...
    { TextId::HINT_STAGE3_2, u8"不要這麼輕易就\n想依賴提示好嗎\n好啦，快點往下一關前進吧!!" }, // [main.cpp:10518-10520] そんな容易に\nヒントに頼るもんじゃないぞ...
    { TextId::HINT_STAGE4_1, u8"直視眼前的最終關卡。    \n只要通關就能迎來結局!!    \n你現在想從那個水管退縮也行噢？" }, // [main.cpp:10524-10526] 真正面のファイナルステージ。...
    { TextId::HINT_STAGE4_2, u8"地板結冰了，超級無敵滑的噢。" }, // [main.cpp:10531] 床が凍ってるから、すっごい滑るよ。
    { TextId::HINT_STAGE4_3, u8"誒？我嗎！？ \n哎呀，我只是一個路過的\n提示方塊而已。\n絕對不是什麼可疑的方塊噢\n                          (…嘖)" }, // [main.cpp:10538-10543] え？私ですか！？...

    // Credits
    { TextId::CREDIT_TITLE, u8"製作・參與遊玩人員名單" }, // [main.cpp:1067] 制作・プレイに関わった方々
    { TextId::CREDIT_SENPAI_XZ, u8"前輩　Ｘ～Ｚ" }, // [main.cpp:1071] 先輩　Ｘ～Ｚ
    { TextId::CREDIT_FRIEND_WILLOWLET, u8"友人　willowlet" }, // [main.cpp:1074, 1076, 1086] 友人　willowlet
    { TextId::CREDIT_FRIEND_ANN, u8"友人２　ann" }, // [main.cpp:1078] 友人２　ann
    { TextId::CREDIT_SPECIAL_THANKS, u8"特別銘謝" }, // [main.cpp:1079] ご協力
    { TextId::CREDIT_T_SENPAI, u8"Ｔ前輩" }, // [main.cpp:1080] Ｔ先輩
    { TextId::CREDIT_S_SENPAI, u8"Ｓ前輩" }, // [main.cpp:1081] Ｓ先輩
    { TextId::CREDIT_MOVIE_TECH, u8"影片技術提供" }, // [main.cpp:1082] 動画技術提供
    { TextId::CREDIT_K_SENPAI, u8"Ｋ前輩" }, // [main.cpp:1083] Ｋ先輩
    { TextId::CREDIT_MOVIE_EDIT, u8"影片錄製・剪輯・後製轉檔" }, // [main.cpp:1084] 動画キャプチャ・編集・エンコード
    { TextId::CREDIT_WILLOWLET, u8"willowlet" }, // [main.cpp:1086] willowlet
    { TextId::CREDIT_PROG_ART, u8"程式設計・美術・腳本・影片剪輯" }, // [main.cpp:1087] プログラム・描画・ネタ・動画編集
    { TextId::CREDIT_CHII, u8"ちぃ" } // [main.cpp:1089] ちぃ
};

const std::string& TextManager::Get(TextId id) {
    if (m_Texts.find(id) != m_Texts.end()) {
        return m_Texts.at(id);
    }
    throw std::runtime_error("TextId not found in TextManager");
}

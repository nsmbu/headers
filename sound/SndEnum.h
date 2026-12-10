#pragma once

enum ESnd_MenuState
{
    
};

enum ESnd_Scene
{
    cSndScene_Boot                  = 0,
    cSndScene_Unk1                  = 1,
    cSndScene_Unk2                  = 2,
    cSndScene_Title                 = 3,
    cSndScene_Menu_0                = 4,
    cSndScene_GameSetup             = 5,
    cSndScene_MultiPlayCourseSelect = 6,
    cSndScene_Menu_3                = 7,
    cSndScene_W1                    = 8,
    cSndScene_W2                    = 9,
    cSndScene_W3                    = 10,
    cSndScene_W4                    = 11,
    cSndScene_W5                    = 12,
    cSndScene_W6                    = 13,
    cSndScene_W7                    = 14,
    cSndScene_W8                    = 15,
    cSndScene_W9                    = 16,
    cSndScene_Game                  = 17,
    cSndScene_GameOver              = 18,
    cSndScene_Result                = 19,
    cSndScene_MultiFail             = 20,
    cSndScene_DemoOp                = 21,
    cSndScene_DemoEd                = 22,
    cSndScene_Unk23                 = 23,
    cSndScene_StaffCredit           = 24,
    cSndScene_ChallengeRetry        = 25,
    cSndScene_ChallengeResult       = 26,
    cSndScene_CoinEdit              = 27,
    cSndScene_SendMessageConfirm    = 28,

    cSndScene_Num
};

enum ESnd_GameFx
{
                        // NSMBW    | NSMBU (Translated)                    | NSMBU (Original)
    cEffect_Soto = 0,   // SOTO     | Outside                               | 外
    cEffect_Chika,      // CHIKA    | Underground                           | 地下
    cEffect_Chika_S,    // CHIKA_S  | Small Underground                     | 小地下           | (S = Small)
    cEffect_Water,      // WATER    | Underwater                            | 水中
    cEffect_Boss,       // BOSS     | Boss Room                             | ボス部屋
    cEffect_Toride,     // TORIDE   | Fortress / Tower                      | 砦
    cEffect_Shiro,      // SHIRO    | Castle                                | 城
    cEffect_Obake,      // OBAKE    | Haunted House / Ghost House           | お化け屋敷
    cEffect_Dokan,      // DOKAN    | Painting                              | 絵画
    cEffect_Gake,       // GAKE     | Cliff / Mountain                      | 崖
    cEffect_House,      // HOUSE    | Small Room                            | 小部屋
    cEffect_Chika_Sa,   // CHIKA_SA | Desert Underground                    | 砂漠地下          | (Sa = Sabaku)
    cEffect_Boss_Jr,    // BOSS_JR  | Jr. Battle                            | Jr.戦
    cEffect_Kurayami,   // KURAYAMI | Darkness Underground                  | 暗闇地下
    cEffect_Chika_Ka,   // CHIKA_KA | Volcano Interior / Lava Underground   | 火山内部          | (Ka = Kazan)
    cEffect_Default     // DEFAULT  | Default (non-course)                  | デフォルト（コース以外）
};

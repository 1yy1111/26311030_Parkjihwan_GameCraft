#pragma once

enum class TextureType
{
    Background,
    TitleLogo,

    // Player
    Player,
    PlayerGun,

    // BowlingBall
    StraightBallRoll,
    StraightBallDestroy,

    CurveBallRoll,
    CurveBallDestroy,

    ZigzagBallRoll,
    ZigzagBallDestroy,

    BounceBallRoll,
    BounceBallDestroy,

    // Item
    SpeedItem,
    InvincibleItem,
    AmmoItem,

    // Button
    ButtonStart,
    ButtonMenu,
    ButtonBack,
    ButtonResume,
    ButtonRestart,
    ButtonTitle,
    ButtonExit,

    // Sound Button
    ButtonOnSelected,
    ButtonOnUnselected,
    ButtonOffSelected,
    ButtonOffUnselected,

    // Panel
    MenuPanel,

    // HUD
    HudScorePanel,
    HudItemSlot
};

enum class SoundType
{
    BGM,
    GameStart,
    GameOver,
    ItemPickup,
    GunShoot,
    BallDestroy
};

enum class FontType
{
    Normal,
    Score,
    ResultTitle
};
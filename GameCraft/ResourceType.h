#pragma once

enum class TextureType
{
    Background,
    TitleLogo,

    Player,
    PlayerGun,

    StraightBallRoll,
    StraightBallDestroy,

    CurveBallRoll,
    CurveBallDestroy,

    ZigzagBallRoll,
    ZigzagBallDestroy,

    BounceBallRoll,
    BounceBallDestroy,

    SpeedItem,
    InvincibleItem,
    AmmoItem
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
    Score
};
#pragma once

#define NUM_CARS 64

enum Flags {
    CheckeredFlag       = 0x00000001,
    WhiteFlag           = 0x00000002,
    GreenFlag           = 0x00000004,
    YellowFlag          = 0x00000008,
    RedFlag             = 0x00000010,
    BlueFlag            = 0x00000020,
    DebrisFlag          = 0x00000040,
    CrossedFlag         = 0x00000080,
    YellowFlagWaving    = 0x00000100,
    OneToGreenFlag      = 0x00000200,
    GreenFlagHeld       = 0x00000400,
    TenToGoFlag         = 0x00000800,
    FiveToGoFlag        = 0x00001000,
    RandomFlagWaving    = 0x00002000,
    CautionFlag         = 0x00004000,
    CautionFlagWaving   = 0x00008000,

    BlackFlag           = 0x00010000,
    DqFlag              = 0x00020000,
    ServicibleFlag      = 0x00040000,
    FurledFlag          = 0x00080000,
    RepairFlag          = 0x00100000,
    DqScoringInvFlag    = 0x00200000
};

enum TrkLoc {
    NotInWorld = -1,
    OffTrack = 0,
    InPitStall = 1,
    ApproachingPits = 2,
    OnTrack = 3
};

enum SessionState {
    Invalid = 0,
    GetInCar = 1,
    Warmup = 2,
    ParadeLaps = 3,
    Racing = 4,
    Checkered = 5,
    CoolDown = 6
};

enum PitSvFlag {
    LFTireChange = 0x0001,
    RFTireChange = 0x0002,
    LRTireChange = 0x0004,
    RRTireChange = 0x0008,
    FuelFill = 0x0010,
    WindshieldTearoff = 0x0020,
    FastRepair = 0x0040
};

enum SkyState {
    Clear = 0,
    PartlyCloudy,
    MostlyCloudy,
    Overcast
};

enum TrackWetness {
    Dry = 0,
    MostlyDry,
    VeryLightlyWet,
    LightlyWet,
    ModeratelyWet,
    VeryWet,
    ExtremelyWet
};

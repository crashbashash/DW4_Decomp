-- first.lua
-- Begins the stage once its files are loaded. On the first visit a scene introduces Cockatrimon with an info window,
-- and flag 357 (introduction seen) is set so that it plays only once; later the players just make their entrance.
-- Every time, one of six enemy groups (a00 to a05) is started at random, with odds that depend on the armor player 1
-- wears.
mswk63036 = "DMINFOFONT01/font00/I<9>"
mswk63037 = "DMINFOFONT02/font00/I<10>"
mswk63038 = "DMINFOFONT02/font01/I<11>"
mswk63039 = "DMINFOFONT02/font02/I<12>"
-- Flag 357: the introduction of Cockatrimon has been seen. Only this script asks for it in this stage.
if be:FLGisOn(357) == 0 then
    -- A global for the stage's other scripts; nothing here reads it. 410 is presumably frames, but its use is not
    -- shown here.
    g_delayTime = 410
    be:FLGset(357, 1)
    -- All models stand still while the scene plays, and its own camera is used.
    be:sd("MODELCTRL", nil, -1, "OFCTRL")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "Sdc0104a")
    -- Enemy group 18 brings the Cockatrimon that is shown; the scene waits until it is there, then holds it still.
    be:DMsetSD("GENERATER", nil, -1, "START", "GENE-018", 10)
    be:DMchkSD("MODELCTRL", "e_cockatri", -1, "ISRUN", "==0")
    be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
    -- Info window with the name, kind, attack and description of Cockatrimon.
    funcOpenDigimonInfoWin(mswk63036, mswk63037, mswk63038, mswk63039, 90)
    -- Waits until the window has appeared, then until it is gone.
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "!=0")
    -- Behind a dark screen the usual camera returns and Cockatrimon vanishes; then the picture gets light and all may
    -- move again.
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 30)
    be:DMsetSD("ENEMY", "e_cockatri", -1, "SQ_ERAS", 30)
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT", 30)
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 40)
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 70)
    be:DMsetSD("MATCTRL", nil, -1, "RESTART", 70)
    be:DMrun()
-- Later visits: no introduction, only the players' entrance.
elseif be:FLGisOn(357) == 1 then
    -- Entrance the party came through: 0 the usual one, 1 another way in, 2 the one the Gate Disk pad of this stage
    -- uses.
    if be:PLAYERgetPos() == 0 then
        funcStageIn("stay")
    elseif be:PLAYERgetPos() == 1 then
        funcStageIn("stay")
    elseif be:PLAYERgetPos() == 2 then
        funcStageIn("trans")
    end
end
-- Does player 1 wear armor 27 of the table armor2? Which armors 27, 28 and 29 are is not known here.
if be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 27, 0, 0) == 1 then
    -- Only the range of the random number differs by armor. Groups a01 to a05 keep 20, 16, 12, 8 and 5 numbers, a00
    -- gets the rest.
    local random = be:SYSgetRandom(300)
    -- Armor 27: a00 comes in about 80 of 100 cases, a05, the rarest, in under 2.
    if random >= 61 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a00")
    elseif random >= 41 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a01")
    elseif random >= 25 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a02")
    elseif random >= 13 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a05")
    end
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 28, 0, 0) == 1 then
    -- Armor 28: a smaller range, so a01 to a05 come more often; a00 in about 75 of 100 cases.
    local random = be:SYSgetRandom(240)
    if random >= 61 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a00")
    elseif random >= 41 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a01")
    elseif random >= 25 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a02")
    elseif random >= 13 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a05")
    end
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 29, 0, 0) == 1 then
    -- Armor 29: the best odds for the rarer groups; a00 in about 66 of 100 cases.
    local random = be:SYSgetRandom(180)
    if random >= 61 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a00")
    elseif random >= 41 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a01")
    elseif random >= 25 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a02")
    elseif random >= 13 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a05")
    end
-- None of the three armors: a00 comes in about 85 of 100 cases, the others are rarest.
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 29, 0, 0) == 0 and be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 28, 0, 0) == 0 and be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 27, 0, 0) == 0 then
    local random = be:SYSgetRandom(420)
    if random >= 61 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a00")
    elseif random >= 41 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a01")
    elseif random >= 25 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a02")
    elseif random >= 13 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-a05")
    end
end
-- For every visit: the players' status panels, the prepared parts of the stage's picture, all layers, and the picture
-- gets light.
funcPlayerStatusSet()
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60", 5)

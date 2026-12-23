-- first.lua
-- When the stage begins, brings the players in by their entrance and starts two randomly chosen enemy groups, one of
-- a00 to a05 and one of b00 to b05, with odds that depend on player 1's armor. On the first visit (flag 360 off) it
-- sets the flag and first introduces either Otamamon or Gekomon in a scene.

-- Texts of the two introductions: name, kind, attack and description, first for Otamamon (e_otama), then for Gekomon
-- (e_geko).
mswk63028 = "DMINFOFONT01/font00/I<9>"
mswk63029 = "DMINFOFONT02/font00/I<10>"
mswk63030 = "DMINFOFONT02/font01/I<11>"
mswk63031 = "DMINFOFONT02/font02/I<12>"
mswk63032 = "DMINFOFONT01/font00/I<13>"
mswk63033 = "DMINFOFONT02/font00/I<10>"
mswk63034 = "DMINFOFONT02/font01/I<14>"
mswk63035 = "DMINFOFONT02/font02/I<15>"
-- Flag 360: one of the two Digimon has been introduced. Only the one drawn here is ever shown, as the flag then stays
-- on.
if be:FLGisOn(360) == 0 then
    -- Not used again in this script; the function library func.lua reads g_delayTime. It is longer when the
    -- introduction plays.
    g_delayTime = 630
    local random = be:SYSgetRandom(100)
    -- 51 in 100: Otamamon. Group 89 puts it before the scene's camera, and it is held still.
    if random <= 50 then
        be:FLGset(360, 1)
        be:sd("MODELCTRL", nil, -1, "OFCTRL")
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "Sdc0301a")
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-89", 10)
        be:DMchkSD("MODELCTRL", "e_otama", -1, "ISRUN", "==0")
        be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
        funcOpenDigimonInfoWin(mswk63028, mswk63029, mswk63030, mswk63031, 90)
        -- Waits until the information window has appeared and is gone again.
        be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "!=0")
        -- The picture goes dark; meanwhile the shown enemy vanishes and the usual camera returns.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 30)
        be:DMsetSD("ENEMY", "e_otama", -1, "SQ_ERAS", 30)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "!=0")
        be:DMchkSD("MODELCTRL", "e_otama", -1, "ISRUN", "!=0")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 40)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "==0")
    -- Otherwise the same scene with Gekomon, from group 90.
    elseif random <= 100 then
        be:FLGset(360, 1)
        be:sd("MODELCTRL", nil, -1, "OFCTRL")
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "Sdc0301b")
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-90", 10)
        be:DMchkSD("MODELCTRL", "e_geko", -1, "ISRUN", "==0")
        be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
        funcOpenDigimonInfoWin(mswk63032, mswk63033, mswk63034, mswk63035, 90)
        be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "!=0")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 30)
        be:DMsetSD("ENEMY", "e_geko", -1, "SQ_ERAS", 30)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "!=0")
        be:DMchkSD("MODELCTRL", "e_geko", -1, "ISRUN", "!=0")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 40)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "==0")
    end
elseif be:PLAYERgetPos() == 0 then
    g_delayTime = 220
end
-- Entrance 0, the usual one: a camera scene in which the players come in one after another, 20 frames apart.
if be:PLAYERgetPos() == 0 then
    local local_0
    local offset = 100
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "campoint00")
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", offset)
            offset = offset + 20
        end
    end
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
    be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
    be:DMsetSD("MATCTRL", nil, -1, "RESTART")
    be:DMrun()
-- Entrances 2 and 4 belong to the two Gate Disk pads, 3 is the return gate. Where 1 and 5 lie is not shown here.
elseif be:PLAYERgetPos() == 1 then
    funcStageIn("stay")
elseif be:PLAYERgetPos() == 2 then
    funcStageIn("trans")
elseif be:PLAYERgetPos() == 3 then
    funcStageIn("stay")
elseif be:PLAYERgetPos() == 4 then
    funcStageIn("trans")
elseif be:PLAYERgetPos() == 5 then
    funcStageIn("stay")
end
-- First group, a00 to a05. Rows 27, 28 and 29 of the armor table draw from 300, 240 and 180 instead of 420.
if be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 27, 0, 0) == 1 then
    local random = be:SYSgetRandom(300)
    -- The limits stay the same, so a smaller range makes a01 to a05 likelier: a05 is 5 in 300 here, 5 in 420 without
    -- such armor.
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
-- Player 1 wears none of the three armors: the usual odds, a00 in 359 of 420 cases.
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
-- Second group, b00 to b05: a new draw with the same odds. What the groups contain is in the stage's generator files.
if be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 27, 0, 0) == 1 then
    local random = be:SYSgetRandom(300)
    if random >= 61 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b00")
    elseif random >= 41 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b01")
    elseif random >= 25 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b02")
    elseif random >= 13 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b05")
    end
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 28, 0, 0) == 1 then
    local random = be:SYSgetRandom(240)
    if random >= 61 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b00")
    elseif random >= 41 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b01")
    elseif random >= 25 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b02")
    elseif random >= 13 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b05")
    end
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 29, 0, 0) == 1 then
    local random = be:SYSgetRandom(180)
    if random >= 61 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b00")
    elseif random >= 41 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b01")
    elseif random >= 25 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b02")
    elseif random >= 13 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b05")
    end
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 29, 0, 0) == 0 and be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 28, 0, 0) == 0 and be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 27, 0, 0) == 0 then
    local random = be:SYSgetRandom(420)
    if random >= 61 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b00")
    elseif random >= 41 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b01")
    elseif random >= 25 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b02")
    elseif random >= 13 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-b05")
    end
end
-- Shows the players' status panels and all layers, and lets the picture grow light.
funcPlayerStatusSet()
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60", 5)

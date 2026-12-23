-- first.lua
-- Runs when the stage begins: on the first visit (flag 356 off) plays a camera scene introducing the enemy e_ogre,
-- later only the players' entrance. Each time it also starts one random enemy group in each of the sets a, b and c;
-- the odds depend on which of three pieces of equipment player 1 wears. Last it shows the players' displays and the
-- stage.
mswk63024 = "DMINFOFONT01/font00/I<9>"
mswk63025 = "DMINFOFONT02/font00/I<10>"
mswk63026 = "DMINFOFONT02/font01/I<11>"
mswk63027 = "DMINFOFONT02/font02/I<12>"
-- Flag 356: the scene introducing e_ogre has been played. Only this script of the stage uses it.
if be:FLGisOn(356) == 0 then
    -- Frames (almost 7 seconds) that the i_breakcur sign waits, so that it opens only after the scene. Set only on
    -- the first visit.
    g_delayTime = 410
    be:FLGset(356, 1)
    be:sd("MODELCTRL", nil, -1, "OFCTRL")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "Sdc0102a")
    -- GENE-00 is the group that brings the e_ogre shown in the scene; the scene waits until it is there.
    be:DMsetSD("GENERATER", nil, -1, "START", "GENE-00", 10)
    be:DMchkSD("MODELCTRL", "e_ogre", -1, "ISRUN", "==0")
    be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
    -- Opens the window that presents the Digimon: its name, kind, attack and a description.
    funcOpenDigimonInfoWin(mswk63024, mswk63025, mswk63026, mswk63027, 90)
    -- Wait until the window is there, then until it has gone again.
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "!=0")
    -- The screen goes dark; the usual camera returns, e_ogre is taken away and everybody may move again.
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 30)
    be:DMsetSD("ENEMY", "e_ogre", -1, "SQ_ERAS", 30)
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT", 30)
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 40)
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 70)
    be:DMsetSD("MATCTRL", nil, -1, "RESTART", 70)
    be:DMrun()
elseif be:FLGisOn(356) == 1 then
    -- Later visits: the way of coming in depends on the entrance. 0 and 1 use 'stay', 2 to 4 use 'trans'; 3 is the
    -- return by the gate.
    if be:PLAYERgetPos() == 0 then
        funcStageIn("stay")
    elseif be:PLAYERgetPos() == 1 then
        funcStageIn("stay")
    elseif be:PLAYERgetPos() == 2 then
        funcStageIn("trans")
    elseif be:PLAYERgetPos() == 3 then
        funcStageIn("trans")
    elseif be:PLAYERgetPos() == 4 then
        funcStageIn("trans")
    end
end
-- Set a: one of six groups. Rows 27, 28, 29 of the table armor2 are equipment of player 1; what the items are called
-- is not known here.
if be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 27, 0, 0) == 1 then
    -- a01 to a05 always win on the same 61 numbers, a05 on only 5. The smaller the range drawn from, the likelier
    -- they are: here 300.
    local random = be:SYSgetRandom(300)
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
    -- With row 28 the range is 240, so the groups a01 to a05 come more often.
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
    -- With row 29 the range is 180: the best odds for a01 to a05, about one in three.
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
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 29, 0, 0) == 0 and be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 28, 0, 0) == 0 and be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 27, 0, 0) == 0 then
    -- With none of the three worn the range is 420: a00 comes in about six of seven cases.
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
-- Set b: the same draw with the same odds. What the groups of the three sets contain is in the stage's generator
-- files.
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
-- Set c: the same ranges, but c01 to c05 win on only 27 numbers, so c00 comes even more often.
if be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 27, 0, 0) == 1 then
    local random = be:SYSgetRandom(300)
    if random >= 27 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c00")
    elseif random >= 20 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c01")
    elseif random >= 14 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c02")
    elseif random >= 9 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c05")
    end
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 28, 0, 0) == 1 then
    local random = be:SYSgetRandom(240)
    if random >= 27 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c00")
    elseif random >= 20 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c01")
    elseif random >= 14 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c02")
    elseif random >= 9 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c05")
    end
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 29, 0, 0) == 1 then
    local random = be:SYSgetRandom(180)
    if random >= 27 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c00")
    elseif random >= 20 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c01")
    elseif random >= 14 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c02")
    elseif random >= 9 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c05")
    end
elseif be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 29, 0, 0) == 0 and be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 28, 0, 0) == 0 and be:SYSctlDeviceFolder("ISEQUIP", 0, "armor2", 27, 0, 0) == 0 then
    local random = be:SYSgetRandom(420)
    if random >= 27 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c00")
    elseif random >= 20 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c01")
    elseif random >= 14 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c02")
    elseif random >= 9 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c03")
    elseif random >= 5 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c04")
    elseif random >= 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-c05")
    end
end
funcPlayerStatusSet()
-- While flag 504 is off, the sign i_breakcur opens; hit_g_boxfield.lua closes it when box 0 is hit. Only developers'
-- shortcuts set 504, which hides the signs of the first two valley stages.
if be:FLGisOn(504) == 0 then
    be:sd("MODELCTRL", "i_breakcur", -1, "SQ_OPEN", g_delayTime)
end
-- Nobody has fallen yet: g_fall0 to g_fall3 are for players 1 to 4, g_fallPos for the place of the fall.
g_fall0 = 0
g_fall1 = 0
g_fall2 = 0
g_fall3 = 0
g_fallPos = 0
-- Four places with directions, one per player, where fallen players are put back.
g_posTbl00 = {"V<-105,138,117.5>/V<0,180,0>", "V<-105,138,132.5>/V<0,180,0>", "V<-112.5,138,125>/V<0,180,0>", "V<-97.5,138,125>/V<0,180,0>"}
-- Shows the prepared switchable parts of the stage's picture.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60", 5)

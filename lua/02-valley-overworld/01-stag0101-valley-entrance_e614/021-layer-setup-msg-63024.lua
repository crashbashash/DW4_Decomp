-- first.lua
-- Runs when the stage begins. On the first visit (flag 355 off) a scene introduces Goburimon or Numemon, chosen at
-- random; then the players come in by the entrance they used. Last it starts enemy group 30, or, when all the story
-- flags 598 to 610 are on, one of the groups e00 to e15 that belongs to the Digimon of player 1.

-- Texts of the window that introduces a Digimon: name, kind, attack, description. The first four, for Ogremon, are
-- not used here.
mswk63024 = "DMINFOFONT01/font00/I<9>"
mswk63025 = "DMINFOFONT02/font00/I<10>"
mswk63026 = "DMINFOFONT02/font01/I<11>"
mswk63027 = "DMINFOFONT02/font02/I<12>"
mswk63040 = "DMINFOFONT01/font00/I<13>"
mswk63041 = "DMINFOFONT02/font00/I<10>"
mswk63042 = "DMINFOFONT02/font01/I<14>"
mswk63043 = "DMINFOFONT02/font02/I<15>"
mswk63084 = "DMINFOFONT01/font00/I<16>"
mswk63085 = "DMINFOFONT02/font00/I<17>"
mswk63086 = "DMINFOFONT02/font01/I<18>"
mswk63087 = "DMINFOFONT02/font02/I<19>"
-- Flag 355: the introduction of this stage has been shown. It is set below, so the scene comes only once.
if be:FLGisOn(355) == 0 then
    -- Frames until the i_breakcur signs open further down: 10.5 seconds, as the introduction plays first.
    g_delayTime = 630
    local random = be:SYSgetRandom(100)
    -- About half the time Goburimon: group 21 appears before the scene's camera and stands still while the window is
    -- open.
    if random <= 50 then
        be:FLGset(355, 1)
        be:sd("MODELCTRL", nil, -1, "OFCTRL")
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "Sdc0101a")
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-21", 10)
        be:DMchkSD("MODELCTRL", "e_goburi", -1, "ISRUN", "==0")
        be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
        funcOpenDigimonInfoWin(mswk63040, mswk63041, mswk63042, mswk63043, 90)
        be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "!=0")
        -- The picture goes dark, the enemies shown are removed behind it, and it gets light again.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 30)
        be:DMsetSD("ENEMY", "e_goburi", -1, "SQ_ERAS", 30)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "!=0")
        be:DMchkSD("MODELCTRL", "e_goburi", -1, "ISRUN", "!=0")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 40)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "==0")
    -- Otherwise the same scene with Numemon, group 22.
    elseif random <= 100 then
        be:FLGset(355, 1)
        be:sd("MODELCTRL", nil, -1, "OFCTRL")
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "Sdc0101c")
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-22", 10)
        be:DMchkSD("MODELCTRL", "e_nume", -1, "ISRUN", "==0")
        be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
        funcOpenDigimonInfoWin(mswk63084, mswk63085, mswk63086, mswk63087, 90)
        be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_dminfown", 0, "ISRUN", "!=0")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 30)
        be:DMsetSD("ENEMY", "e_nume", -1, "SQ_ERAS", 30)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "!=0")
        be:DMchkSD("MODELCTRL", "e_nume", -1, "ISRUN", "!=0")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 40)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "==0")
    end
-- No introduction, but the usual entrance: the signs wait only for the walk-in, a little under 4 seconds.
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
    -- When the camera scene is over: usual camera, players and models act again, and the areas on the ground work.
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
    be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
    be:DMsetSD("MATCTRL", nil, -1, "RESTART")
    be:DMrun()
-- Entrances 1, 2 and 4 have no camera scene. Which exits lead to them is not shown here.
elseif be:PLAYERgetPos() == 1 then
    funcStageIn("stay")
elseif be:PLAYERgetPos() == 2 then
    funcStageIn("stay")
-- Entrance 3: back by the return gate.
elseif be:PLAYERgetPos() == 3 then
    funcStageIn("trans")
elseif be:PLAYERgetPos() == 4 then
    funcStageIn("stay")
end
funcPlayerStatusSet()
-- While flag 504 is off, the i_breakcur signs open. start.lua places three of them under the same condition; only the
-- developers' shortcuts turn 504 on.
if be:FLGisOn(504) == 0 then
    be:sd("MODELCTRL", "i_breakcur", -1, "SQ_OPEN", g_delayTime)
end
-- Flags 598 to 610 are story flags, among them the scenes of bosses 1 to 3, dungeon 4 and the final boss. epic.lua
-- clears them all.
if be:FLGisOn(598) == 1 and be:FLGisOn(599) == 1 and be:FLGisOn(600) == 1 and be:FLGisOn(601) == 1 and be:FLGisOn(602) == 1 and be:FLGisOn(603) == 1 and be:FLGisOn(604) == 1 and be:FLGisOn(605) == 1 and be:FLGisOn(606) == 1 and be:FLGisOn(607) == 1 and be:FLGisOn(608) == 1 and be:FLGisOn(609) == 1 and be:FLGisOn(610) == 1 then
    -- One group for each of the 16 playable Digimon; only player 1's form counts. What is in the groups is in the
    -- generator files.
    local playerName = be:SYSgetPlayerName(0)
    if playerName == "p_agumon" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e00")
    elseif playerName == "p_vmon" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e01")
    elseif playerName == "p_girumon" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e02")
    elseif playerName == "p_dorumon" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e03")
    elseif playerName == "p_weregaru" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e04")
    elseif playerName == "p_hekabut" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e05")
    elseif playerName == "p_wargrey" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e06")
    elseif playerName == "p_angelr" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e07")
    elseif playerName == "p_beelzeb" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e08")
    elseif playerName == "p_alpha" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e09")
    elseif playerName == "p_bwargrey" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e10")
    elseif playerName == "p_impdrafm" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e11")
    elseif playerName == "p_impdrapm" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e12")
    elseif playerName == "p_metalgaru" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e13")
    elseif playerName == "p_dukecrim" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e14")
    elseif playerName == "p_susanoo" then
        be:sd("GENERATER", nil, -1, "START", "GENE-e15")
    end
else
    -- The usual case: not all of the story flags are on.
    be:sd("GENERATER", nil, -1, "START", "GENE-30")
end
-- Shows the prepared parts of the stage's picture.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60", 5)

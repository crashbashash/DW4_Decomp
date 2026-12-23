-- mate02.lua
-- The Terminal's return gate: when all players stand on this area, offers to take them back to the dungeon or field
-- where the Gate Disk was last used (stored by gatedisc.lua). Does nothing without a stored gate, while flag 3 (Death
-- Valley's boss is beaten) is on, or while flag 409 (quest act in progress) is on.

-- Despite its name it asks and also changes the stage. arg_0 is the stage, arg_1 the entrance there, text the name of
-- the place; arg_3 is never used.
local showText = function(arg_0, arg_1, text, arg_3)
    local playerNo
    -- The first player who has just entered the area; the window and its cursor are his.
    playerNo = be:MATgetPlayerNo()
    -- Takes away the names of floor points and their signs, which the players may still have on the screen.
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font00/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font01/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font02/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font03/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font04/CLR", 5)
    be:DMsetSD("MODELCTRL", "i_stpnl06", -1, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "i_pointcur", -1, "SQ_CLOSE")
    -- The picture goes half dark; players and enemies stand still while the question is open.
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BHLFOUT30")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    if text then
        be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "GENERATE", "SQ_STOPEN", 10)
        be:DMsetSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GENERATE", "V<0,-16,0>/V<0,0,0>", 10)
        be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "STCHGFONT00/font00/CENTER")
        -- The text has the colour of the player who chooses: red, blue, yellow or green for players 1 to 4.
        if playerNo == 0 then
            be:DMsetSD("TEXTCTL", nil, -1, "COLOR", "STCHGFONT00/font00/V<1.0,0.57,0.57>")
        elseif playerNo == 1 then
            be:DMsetSD("TEXTCTL", nil, -1, "COLOR", "STCHGFONT00/font00/V<0.57,0.57,1.0>")
        elseif playerNo == 2 then
            be:DMsetSD("TEXTCTL", nil, -1, "COLOR", "STCHGFONT00/font00/V<1.0,1.0,0.57>")
        elseif playerNo == 3 then
            be:DMsetSD("TEXTCTL", nil, -1, "COLOR", "STCHGFONT00/font00/V<0.57,1.0,0.57>")
        end
        be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", text, 10)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STCHGFONT00/font00/SET", 30)
    -- A window without text. Not used here, every call below passes one.
    else
        be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "GENERATE", "SQ_OPEN", 10)
        be:DMsetSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GENERATE", 10)
    end
    -- Waits until the window and the cursor are there, then as long as the player is still choosing.
    be:DMchkSD("MODELCTRL", "i_zzstchgwb", playerNo, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "!=0")
    be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISSELECTNOW", "==1")
    if text then
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STCHGFONT00/font00/CLR")
        be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "SQ_CLOSE")
    else
        be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "SQ_CLOSE")
    end
    be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "==0")
    be:DMswtSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GETSELECT")
    -- First answer: go. The players leave one after another, 20 frames apart.
    be:DMcase(0)
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
    local local_5
    local offset = 40
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
            offset = offset + 20
        end
    end
    -- The picture closes; the scene waits until it is fully covered (SQ_STCHANGELP) before the stage changes.
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
    -- Forgets the stored gate, so each use of the Gate Disk is good for one way back.
    be:DMsetLua("gateclear.lua")
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<" .. arg_1 .. ">", 10)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", arg_0, 10)
    -- Second answer, and -1 for cancelled: light again, everybody may move, the party stays.
    be:DMcase(1)
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
    be:DMcase(-1)
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
    be:DMswtEnd()
    be:DMrun()
end
-- Stage and entrance of the last gate; 'GateOff' means there is none.
local gateStageName = be:SYSgetGateStageName()
local gateStageNo = be:SYSgetGateStageNo()
-- Why flag 3 closes the gate is not said; in that chapter start.lua also switches g_cytelep1 off and mate00 offers no
-- region.
if be:FLGisOn(3) ~= 1 and gateStageName ~= "GateOff" and be:MATisAllPlayer() == 1 and be:FLGisOn(409) == 0 then
    -- Dungeons of Death Valley: dng101 Humid Cave, dng102 Cliff Dungeon, dng103 Dome Base.
    if gateStageName == "dng101b2" then
        mswk70029 = "STCHGFONT00/font00/I<60>"
        showText(gateStageName, gateStageNo, mswk70029, 1)
    elseif gateStageName == "dng102b2" or gateStageName == "dng102b3" then
        mswk70030 = "STCHGFONT00/font00/I<61>"
        showText(gateStageName, gateStageNo, mswk70030, 1)
    elseif gateStageName == "dng103f2" then
        mswk70031 = "STCHGFONT00/font00/I<62>"
        showText(gateStageName, gateStageNo, mswk70031, 1)
    -- Dungeons of Dry Land: dng204 Sand Labyrinth, dng205 Ancient Ruins, dng206 Virus Lab.
    elseif gateStageName == "dng204b2" then
        mswk70032 = "STCHGFONT00/font00/I<63>"
        showText(gateStageName, gateStageNo, mswk70032, 1)
    elseif gateStageName == "dng205b2" or gateStageName == "dng205b3" then
        mswk70033 = "STCHGFONT00/font00/I<64>"
        showText(gateStageName, gateStageNo, mswk70033, 1)
    elseif gateStageName == "dng206f2" then
        mswk70034 = "STCHGFONT00/font00/I<65>"
        showText(gateStageName, gateStageNo, mswk70034, 1)
    -- Dungeons of Venom Jungle: dng307 Geko Path, dng308 Vine Tunnel, dng309 Vein, dng310 Dread Bridge.
    elseif gateStageName == "dng307b2" then
        mswk70035 = "STCHGFONT00/font00/I<66>"
        showText(gateStageName, gateStageNo, mswk70035, 1)
    elseif gateStageName == "dng308b2" or gateStageName == "dng308b3" then
        mswk70036 = "STCHGFONT00/font00/I<67>"
        showText(gateStageName, gateStageNo, mswk70036, 1)
    elseif gateStageName == "dng309b2" or gateStageName == "dng309b3" or gateStageName == "dng309b4" then
        mswk70037 = "STCHGFONT00/font00/I<68>"
        showText(gateStageName, gateStageNo, mswk70037, 1)
    elseif gateStageName == "dng310f2" then
        mswk70038 = "STCHGFONT00/font00/I<69>"
        showText(gateStageName, gateStageNo, mswk70038, 1)
    -- Dungeons of Machine Pit: dng411 Mecha Nest, dng412 Electro Mine.
    elseif gateStageName == "dng411b2" or gateStageName == "dng411b3" then
        mswk70039 = "STCHGFONT00/font00/I<70>"
        showText(gateStageName, gateStageNo, mswk70039, 1)
    elseif gateStageName == "dng412b2" or gateStageName == "dng412b3" or gateStageName == "dng412b4" then
        mswk70040 = "STCHGFONT00/font00/I<71>"
        showText(gateStageName, gateStageNo, mswk70040, 1)
    -- Fields of Death Valley: stag0101 Goblin Pass, stag0102 Abyss of Grief, stag0104 Doom Dome.
    elseif gateStageName == "stag0101" then
        mswk70001 = "STCHGFONT00/font00/I<72>"
        showText(gateStageName, gateStageNo, mswk70001, 1)
    elseif gateStageName == "stag0102" then
        mswk70002 = "STCHGFONT00/font00/I<73>"
        showText(gateStageName, gateStageNo, mswk70002, 1)
    elseif gateStageName == "stag0104" then
        mswk70004 = "STCHGFONT00/font00/I<74>"
        showText(gateStageName, gateStageNo, mswk70004, 1)
    -- Fields of Dry Land: stag0201 Mummy Desert, stag0202 Grief Wasteland, stag0204 Station X.
    elseif gateStageName == "stag0201" then
        mswk70011 = "STCHGFONT00/font00/I<75>"
        showText(gateStageName, gateStageNo, mswk70011, 1)
    elseif gateStageName == "stag0202" then
        mswk70013 = "STCHGFONT00/font00/I<76>"
        showText(gateStageName, gateStageNo, mswk70013, 1)
    elseif gateStageName == "stag0204" then
        mswk70014 = "STCHGFONT00/font00/I<77>"
        showText(gateStageName, gateStageNo, mswk70014, 1)
    -- Fields of Venom Jungle: stag0301 Gekogeko Land, stag0302 Mangrove Forest, stag0304 Dread Note.
    elseif gateStageName == "stag0301" then
        mswk70017 = "STCHGFONT00/font00/I<78>"
        showText(gateStageName, gateStageNo, mswk70017, 1)
    elseif gateStageName == "stag0302" then
        mswk70018 = "STCHGFONT00/font00/I<79>"
        showText(gateStageName, gateStageNo, mswk70018, 1)
    elseif gateStageName == "stag0304" then
        mswk70020 = "STCHGFONT00/font00/I<80>"
        showText(gateStageName, gateStageNo, mswk70020, 1)
    else
        -- The developers' warning that an unknown stage name is stored; shows nothing in the finished game.
        be:MsgBox("不正なステージ名「" .. gateStageName .. "」が登録されているようです", gateStageNo)
    end
end

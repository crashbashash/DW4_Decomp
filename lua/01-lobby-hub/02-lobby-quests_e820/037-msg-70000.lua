-- mate00.lua
-- Lobby gate to the four regions: when all players stand on it, offers those opened by the story chapter so far and
-- takes the party to the chosen one. In the chapters of flags 1 (lessons) and 3 (Death Valley's boss is beaten) it
-- offers nothing. While flag 409 (quest act in progress) is on, the only destination is the Battle Arena, stag0401 at
-- entrance 3.

-- Despite its name it asks and also changes the stage. It takes three values for each line of the list: stage,
-- entrance, text.
local showText = function(...)
    local local_1
    local ramNo = 0
    local count = 0
    -- The picture goes half dark; players and enemies stand still while the list is open.
    be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BHLFOUT30")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- Only every third value is a text; i / 3 is its line in the window. count becomes the number of places offered.
    for i = 1, arg.n do
        local local_7 = strfind(arg[i], "STCHGFONT")
        if local_7 == 1 then
            be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "STCHGFONT01/font0" .. i / 3 .. "/CENTER")
            be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", arg[i])
            be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STCHGFONT01/font0" .. i / 3 .. "/SET", 22)
            count = count + 1
        end
    end
    -- A cursor with as many lines as there are places. The scene waits until it is there, then as long as the player
    -- is still choosing.
    be:DMsetSD("SELECTCTRL", "i_zzstchgcur", ramNo, "GENERATE", "I<" .. arg.n / 3 .. ">", 12)
    be:DMchkSD("SELECTCTRL", "i_zzstchgcur", ramNo, "ISEND", "!=0")
    be:DMchkSD("SELECTCTRL", "i_zzstchgcur", ramNo, "ISSELECTNOW", "==1")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STCHGFONT01/font01/CLR")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STCHGFONT01/font02/CLR")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STCHGFONT01/font03/CLR")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STCHGFONT01/font04/CLR")
    be:DMchkSD("SELECTCTRL", "i_zzstchgcur", ramNo, "ISEND", "==0")
    be:DMswtSD("SELECTCTRL", "i_zzstchgcur", ramNo, "GETSELECT")
    -- First line chosen. The next three cases are the same for lines 2 to 4, each with its own three values.
    be:DMcase(0)
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
    if count >= 1 then
        local local_4 = arg[1]
        local local_5 = arg[2]
        local local_6
        local offset = 40
        -- Forgets the return gate: whoever leaves for a region here can no longer go back by mate02 to where the Gate
        -- Disk was used.
        be:DMsetLua("gateclear.lua")
        be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        -- The players leave one after another, 20 frames apart; then the picture closes and the stage changes.
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
                offset = offset + 20
            end
        end
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<" .. local_5 .. ">", offset + 130)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", local_4, offset + 130)
    end
    be:DMcase(1)
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
    if count >= 2 then
        local local_4 = arg[4]
        local local_5 = arg[5]
        local local_6
        local offset = 40
        be:DMsetLua("gateclear.lua")
        be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
                offset = offset + 20
            end
        end
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<" .. local_5 .. ">", offset + 130)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", local_4, offset + 130)
    end
    be:DMcase(2)
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
    if count >= 3 then
        local local_4 = arg[7]
        local local_5 = arg[8]
        local local_6
        local offset = 40
        be:DMsetLua("gateclear.lua")
        be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
                offset = offset + 20
            end
        end
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<" .. local_5 .. ">", offset + 130)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", local_4, offset + 130)
    end
    be:DMcase(3)
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
    if count == 4 then
        local local_4 = arg[10]
        local local_5 = arg[11]
        local local_6
        local offset = 40
        be:DMsetLua("gateclear.lua")
        be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
                offset = offset + 20
            end
        end
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<" .. local_5 .. ">", offset + 130)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", local_4, offset + 130)
    end
    -- Cancelled: light again, everybody may move, the party stays.
    be:DMcase(-1)
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
    be:DMswtEnd()
end
-- Names of the places: Death Valley, Dry Land, Venom Jungle, Machine Pit; the last is the Battle Arena, for quests.
mswk70000 = "STCHGFONT01/font01/I<54>"
mswk70010 = "STCHGFONT01/font02/I<55>"
mswk70016 = "STCHGFONT01/font03/I<56>"
mswk70021 = "STCHGFONT01/font04/I<57>"
mswk70057 = "STCHGFONT01/font01/I<58>"
-- Flag 2: Death Valley is open. It is the only place offered.
if be:FLGisOn(2) == 1 and be:FLGisOn(409) == 0 then
    if be:MATisAllPlayer() == 1 then
        -- Takes away the names of floor points and their signs; the same in each branch below.
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font00/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font01/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font02/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font03/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font04/CLR", 5)
        be:DMsetSD("MODELCTRL", "i_stpnl06", -1, "SQ_CLOSE")
        be:DMsetSD("MODELCTRL", "i_pointcur", -1, "SQ_CLOSE")
        -- While flag 503 is off, the party comes to stag0001 instead of stag0101, under the same name. What flag 503
        -- stands for is not known.
        if be:FLGisOn(503) == 0 then
            showText("stag0001", 0, mswk70000)
        else
            showText("stag0101", 0, mswk70000)
        end
        be:DMrun()
    end
-- Flag 4: Dry Land is open. Two regions.
elseif be:FLGisOn(4) == 1 and be:FLGisOn(409) == 0 then
    if be:MATisAllPlayer() == 1 then
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font00/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font01/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font02/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font03/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font04/CLR", 5)
        be:DMsetSD("MODELCTRL", "i_stpnl06", -1, "SQ_CLOSE")
        be:DMsetSD("MODELCTRL", "i_pointcur", -1, "SQ_CLOSE")
        showText("stag0101", 0, mswk70000, "stag0201", 0, mswk70010)
        be:DMrun()
    end
-- Flag 5: Venom Jungle is open. Three regions.
elseif be:FLGisOn(5) == 1 and be:FLGisOn(409) == 0 then
    if be:MATisAllPlayer() == 1 then
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font00/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font01/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font02/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font03/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font04/CLR", 5)
        be:DMsetSD("MODELCTRL", "i_stpnl06", -1, "SQ_CLOSE")
        be:DMsetSD("MODELCTRL", "i_pointcur", -1, "SQ_CLOSE")
        showText("stag0101", 0, mswk70000, "stag0201", 0, mswk70010, "stag0301", 0, mswk70016)
        be:DMrun()
    end
-- Flag 6: Machine Pit is open. All four regions. Only here the point names are dealt with before the test whether
-- everybody is in the area.
elseif be:FLGisOn(6) == 1 and be:FLGisOn(409) == 0 then
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font00/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font01/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font02/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font03/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font04/CLR", 5)
    be:DMsetSD("MODELCTRL", "i_stpnl06", -1, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "i_pointcur", -1, "SQ_CLOSE")
    if be:MATisAllPlayer() == 1 then
        showText("stag0101", 0, mswk70000, "stag0201", 0, mswk70010, "stag0301", 0, mswk70016, "stag0401", 0, mswk70021)
        be:DMrun()
    end
-- Flag 86: the main story is over. All four regions stay open.
elseif be:FLGisOn(86) == 1 and be:FLGisOn(409) == 0 then
    if be:MATisAllPlayer() == 1 then
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font00/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font01/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font02/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font03/CLR", 5)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font04/CLR", 5)
        be:DMsetSD("MODELCTRL", "i_stpnl06", -1, "SQ_CLOSE")
        be:DMsetSD("MODELCTRL", "i_pointcur", -1, "SQ_CLOSE")
        showText("stag0101", 0, mswk70000, "stag0201", 0, mswk70010, "stag0301", 0, mswk70016, "stag0401", 0, mswk70021)
        be:DMrun()
    end
-- A quest is in progress, in whatever chapter: only the Battle Arena is offered.
elseif be:FLGisOn(409) == 1 and be:MATisAllPlayer() == 1 then
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font00/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font01/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font02/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font03/CLR", 5)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "POINTFONT00/font04/CLR", 5)
    be:DMsetSD("MODELCTRL", "i_stpnl06", -1, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "i_pointcur", -1, "SQ_CLOSE")
    showText("stag0401", 3, mswk70057)
    be:DMrun()
end

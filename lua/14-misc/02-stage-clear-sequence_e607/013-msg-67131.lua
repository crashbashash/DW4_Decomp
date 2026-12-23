-- matz00.lua
-- Exit of the practice stage: when all players stand in it and no scene is playing, a window asks whether to go on to
-- Death Valley (stag0101) or practice again. After ten finished rounds (counter 7 is 10) going on is the only choice;
-- before that, practicing again loads this stage anew through restart.lua.
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    -- Player 1 moves the cursor and answers for the whole party.
    g_messPlayerNo = 0
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- The two lines set here for moving on and practicing again (I<52>, I<53>) are not shown by this file.
    mswk67131 = "TALKFONT02/font01/I<50>"
    mswk67132 = "TALKFONT02/font02/I<51>"
    mswk67133 = "TALKFONT02/font01/I<52>"
    mswk67134 = "TALKFONT02/font02/I<53>"
    mswk67135 = "TALKFONT05/font00/I<54>"
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "GENERATE", "SQ_OPEN")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    local local_0
    local offset = 40
    -- Counter 7 counts the practice rounds; gene03.lua raises it when the last enemies are beaten. At 10 there is no
    -- further practice.
    if be:COUNTERget(7) == 10 then
        be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67131)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font01/SET", 10)
        -- I<1>: a cursor with a single line, and NOCANCEL: the window cannot be cancelled.
        be:DMsetSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GENERATE", "NOCANCEL/I<1>/V<80,-2,0>", 10)
        be:DMchkSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "ISEND", "!=0")
        be:DMchkSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "ISEND", "==0")
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font01/CLR")
        be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
        be:DMcase(0)
        be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "SQ_CLOSE")
        be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "!=0")
        -- Lifts the ban on the Gate Disk that first.lua set for the practice stage.
        be:DMsetSD("NDMWPANEL", nil, -1, "NOGATEDISK", "I<0>")
        for playerIndex = 0, 3 do
            -- Brings the status panels of the joined players back before they leave.
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                be:DMsetSD("MODELCTRL", "i_stpnl01", playerIndex, "SQ_OPEN")
                be:DMsetSD("MODELCTRL", "i_stpnl02", playerIndex, be:SYSgetPlayerName(playerIndex))
                be:DMsetSD("MODELCTRL", "i_stpnl03", playerIndex, "SQ_OPENWN")
                be:DMsetSD("MODELCTRL", "i_stpnl04", playerIndex, "SQ_OPENWN")
            end
        end
        be:DMsetSD("MATCTRL", nil, -1, "PAUSE")
        be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT")
        -- The players leave one after another, each with a delay 20 frames longer than the one before.
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
                offset = offset + 20
            end
        end
        -- The picture closes; when it is covered, the party goes to the usual entrance of Death Valley.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 10)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stag0101", 10)
        be:DMswtEnd()
        be:DMrun()
    else
        -- Fewer than ten rounds: two lines, go to Death Valley or practice again.
        be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67131)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font01/SET", 10)
        be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67132)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font02/SET", 10)
        be:DMsetSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GENERATE", "NOCANCEL/I<2>/V<80,-2,0>", 10)
        be:DMchkSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "ISEND", "!=0")
        be:DMchkSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "ISEND", "==0")
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font01/CLR")
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font02/CLR")
        be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
        -- Death Valley: first a warning that there is no way back to the practice stage, then stchg01.lua lets player
        -- 1 choose between moving on and practicing again.
        be:DMcase(0)
        be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67135)
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
        be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
        be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
        be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
        be:DMsetLua("stchg01.lua")
        -- Practice again: restart.lua lets the players leave and loads this stage anew.
        be:DMcase(1)
        be:DMsetLua("restart.lua")
        be:DMswtEnd()
        be:DMrun()
    end
end

-- stchg01.lua
-- Shows a two-line choice in the message window: the first line sends all players out to stage stag0101, the second
-- runs the restart script, which loads this practice stage again. Another script starts it by name; which one, and
-- the wording of the two lines, is not shown here.
local local_0
-- Frames until the next player leaves; grows by 20 per player so that they go one after another.
local offset = 40
-- The two lines of the choice. Their texts are globals that the calling script must have set.
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67133)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font01/SET", 10)
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67134)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font02/SET", 10)
-- A cursor over two lines that cannot be cancelled. g_messPlayerNo is set elsewhere; it is the cursor's number, by
-- its name the player who chooses.
be:DMsetSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GENERATE", "NOCANCEL/I<2>/V<80,-2,0>", 10)
be:DMchkSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "ISEND", "!=0")
be:DMchkSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font01/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT02/font02/CLR")
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
-- First line chosen: close the window and leave for stag0101.
be:DMcase(0)
be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "SQ_CLOSE")
be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "!=0")
-- 0 lifts the ban on the Gate Disk that first.lua set for this stage.
be:DMsetSD("NDMWPANEL", nil, -1, "NOGATEDISK", "I<0>")
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        -- i_stpnl01 to i_stpnl04 are the parts of each player's status panel; they come back on the screen.
        be:DMsetSD("MODELCTRL", "i_stpnl01", playerIndex, "SQ_OPEN")
        be:DMsetSD("MODELCTRL", "i_stpnl02", playerIndex, be:SYSgetPlayerName(playerIndex))
        be:DMsetSD("MODELCTRL", "i_stpnl03", playerIndex, "SQ_OPENWN")
        be:DMsetSD("MODELCTRL", "i_stpnl04", playerIndex, "SQ_OPENWN")
    end
end
be:DMsetSD("MATCTRL", nil, -1, "PAUSE")
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT")
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- After the last player has gone the picture closes; the stage changes only when it is fully covered.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stag0101", 10)
-- Second line chosen: play the practice stage again from the start.
be:DMcase(1)
be:DMsetLua("restart.lua")
be:DMswtEnd()
be:DMrun()

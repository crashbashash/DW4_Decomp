-- restart.lua
-- Starts the practice stage over when a player chooses this in the choice window of stchg00.lua or stchg01.lua:
-- closes the window, lets the players leave one by one and loads stag0001 again. Clears flag 503 (opening already
-- shown), so that the opening is played again.

-- The players cannot use the Gate Disk from now on.
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
-- Flag 503 off: first.lua plays the opening again when the stage begins, and then sets the flag.
be:FLGset(503, 0)
be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "SQ_CLOSE")
be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "!=0")
local local_0
local offset = 40
-- Opens the players' status panels again. Why this is done just before leaving is not known.
be:DMsetSD("MODELCTRL", "i_stpnl00", 0, "SQ_OPEN")
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("MODELCTRL", "i_stpnl01", playerIndex, "SQ_OPEN")
        be:DMsetSD("MODELCTRL", "i_stpnl02", playerIndex, be:SYSgetPlayerName(playerIndex))
        be:DMsetSD("MODELCTRL", "i_stpnl03", playerIndex, "SQ_OPENWN")
        be:DMsetSD("MODELCTRL", "i_stpnl04", playerIndex, "SQ_OPENWN")
    end
end
-- The areas on the ground are halted, so that none of their scripts starts while the party leaves.
be:DMsetSD("MATCTRL", nil, -1, "PAUSE")
be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- The players leave one after another, 20 frames apart.
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- The picture is covered: SQ_STCHANGE01 is the cover closing, SQ_STCHANGELP means it is closed. Only then is the
-- stage loaded.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 0 is the usual one.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stag0001", 10)
be:DMrun()

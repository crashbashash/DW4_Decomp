-- gatedisc.lua
-- Runs when the Gate Disk is used: stores the gate to return to if one is active (otherwise none), lets the players
-- vanish one after another, fades the screen and takes everybody to stage stagML11, the Main Lobby.

-- -1 means that no scene is playing but a shop or status window is open. Any such window is closed first, and the
-- scene waits until it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
-- Players and enemies stand still; poison, sleep and all raised or lowered values of the players end.
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn, g_GateStage and g_GatePos are globals of this stay: is there a gate to come back to, in which stage, at
-- which entrance. The Terminal's return gate in the lobby leads there.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- The first player vanishes after 40 frames, each further one 20 frames (a third of a second) later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- The closing picture covers the screen; the scene waits until it is there and fully closed (SQ_STCHANGELP).
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- The party arrives at entrance 3 of the lobby. 3 is the number usual for coming back by a gate; what is special
-- about the place is not shown here.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

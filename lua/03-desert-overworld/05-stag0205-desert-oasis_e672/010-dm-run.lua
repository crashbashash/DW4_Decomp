-- gatedisc.lua
-- Runs when the Gate Disk is used: stops players and enemies, stores the stage's gate as the way back if g_GateOn is
-- 1 (otherwise 'GateOff', the return gate is closed), lets the players leave one after another and goes to the Main
-- Lobby (stagML11). g_GateOn is set by func.lua, the library of helper functions.

-- -1: no scene is playing, but a shop or status window (SUBWND) is open. It is removed first, and the scene waits
-- until it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and everything that raises or lowers the players' values.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn, g_GateStage and g_GatePos are globals of this stay: whether there is a way back, to which stage and to
-- which entrance.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- Delay in frames (60 are a second): the first player leaves after 40, each further one 20 later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- After the last player has left, i_fadewn01 begins to cover the picture (SQ_STCHANGE01: it closes).
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- The first check waits as long as a cover is there, the second as long as none is. Why the first is needed is not
-- known.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
-- Waits until the picture is fully covered (SQ_STCHANGELP: it is closed); only then may the stage change.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one for a party that comes back by the gate.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

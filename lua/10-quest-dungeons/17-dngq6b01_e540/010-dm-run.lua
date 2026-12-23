-- gatedisc.lua
-- Runs when the Gate Disk is used: stops players and enemies, stores the active gate pad as the place the return gate
-- leads to (or closes that gate), lets the players vanish one after another and takes them to stage stagML11,
-- entrance 3, the one for coming back by gate. The dungeon's exits and its game over lead to stagML11 too.

-- -1: no scene is playing, but a shop or status window is open. It is closed first.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and also everything that raises or lowers values, the helpful effects too.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn 1: a gate pad is active; g_GateStage and g_GatePos are its stage and entrance. Both are set by func.lua.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- No active pad: the Terminal's return gate is closed.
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
-- i_fadewn01 is the model that covers the picture when a stage is left; SQ_STCHANGE01 closes it.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Waits until an earlier copy of the cover is gone, then until the new one is there, then until it is fully closed
-- (SQ_STCHANGELP).
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one for a party that comes back by the return gate.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

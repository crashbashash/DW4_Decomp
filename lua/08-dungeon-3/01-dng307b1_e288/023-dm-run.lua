-- gatedisc.lua
-- Runs when a player uses the Gate Disk. Closes an open shop or status window, stops players and enemies, stores
-- where the return gate will lead (closed if no gate is active here), lets the players vanish one after another and
-- takes the party to entrance 3 of the stage stagML11.

-- -1: no scene is playing, but a shop or status window is open. It is removed, and the scene waits until it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and everything that raises or lowers values.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn is 1 while a gate is active; g_GateStage and g_GatePos are the stage and entrance to return to.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- No active gate: the return gate stays closed.
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- The first player vanishes after 40 frames, each further one 20 frames later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- The cover i_fadewn01 closes over the picture after the last player has gone.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Waits until the old cover is gone, the new one is there, and it is fully closed (SQ_STCHANGELP).
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one used for coming by the gate.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

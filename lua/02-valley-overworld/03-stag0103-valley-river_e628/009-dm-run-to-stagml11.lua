-- gatedisc.lua
-- Runs when the Gate Disk is used: stores the gate to return to, or none if no gate is on, lets the players leave one
-- after another, fades out and goes to stagML11. What place stagML11 is, the material given here does not show.

-- -1: no scene is playing, but a shop or status window is open. Any such window (name nil, number -1) is told to
-- close.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    -- Put on the scene's list: the scene begins by waiting until the window is gone.
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and everything that raises or lowers values, the helpful effects too.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn, g_GateStage and g_GatePos are script globals: whether a gate is on, and the stage and entrance it leads
-- back to.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- "GateOff" and -1: the Terminal's return gate is closed.
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- The first player leaves after 40 frames, each further one 20 frames later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- i_fadewn01 covers the picture when a stage is left; it starts to close 60 frames after the last player's delay (20
-- from the loop, 40 here).
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Two opposite waits: the first holds while a fade is there, the second until one is there. Why the first is needed
-- is not known.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
-- Waits until the picture is fully covered.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- The party arrives at entrance 3 of stagML11. Why this entrance is used is not shown here.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

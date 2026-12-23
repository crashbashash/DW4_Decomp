-- gatedisc.lua
-- Runs when the Gate Disk is used: stores the gate to come back to (or none if no gate is on), lets the players
-- vanish one after another and takes everybody to stage stagML11. The practice stage's opening script forbids the
-- Gate Disk here.

-- -1: no scene is playing, but a shop or status window is open. It is told to close, and the scene below waits until
-- it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and also everything that raises or lowers the players' values.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn, g_GateStage and g_GatePos: is a gate on, and to which stage and entrance it leads back. They are set by
-- func.lua, the stage's library of helper functions.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- No gate is on: the return gate stays closed.
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- The players vanish 20 frames apart, the first after 40 frames.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- The picture is covered: SQ_STCHANGE01 is the cover closing, SQ_STCHANGELP means it is closed. Only then does the
-- stage change.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- The party arrives at entrance 3 of stagML11. In other stages 3 is the entrance for coming back by the return gate;
-- what it is there is not shown here.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

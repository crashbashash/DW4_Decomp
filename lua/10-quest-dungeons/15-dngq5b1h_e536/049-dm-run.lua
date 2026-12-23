-- gatedisc.lua
-- When the Gate Disk is used, stops players and enemies, records the gate to come back to (or none if no gate pad is
-- active), lets the players vanish one after another and takes them to stage stagML11, where this stage's exit and
-- its game over lead too.

-- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene waits until it is
-- gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn is 1 when a gate pad is active. The Terminal's return gate then leads back to that pad; otherwise it is
-- closed.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- Delay in frames: the first player vanishes after 40, each further one 20 later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- The picture closes after the last player has gone.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Waits until an older copy of the closing picture is gone, then until the new one is there, then until it is fully
-- closed (SQ_STCHANGELP).
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one for coming back by the return gate.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

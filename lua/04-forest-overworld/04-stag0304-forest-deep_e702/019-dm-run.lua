-- gatedisc.lua
-- When the Gate Disk is used, stops players and enemies, plays each player's exit one after another and takes
-- everybody to stage stagML11. Remembers this stage's gate as the way back if g_GateOn is set, otherwise the
-- Terminal's return gate is closed.

-- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene waits until it is
-- gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and everything that raises or lowers the players' values.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateStage and g_GatePos are the stage and entrance to which the Terminal's return gate will lead.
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
-- The model that covers the picture when a stage is left; it comes 40 frames after the delay reached above.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Three waits: until no older copy of the cover is there, until the new one is there, and until it has closed
-- completely.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- The party arrives at entrance 3 of the new stage. What place that entrance is, is not shown here.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

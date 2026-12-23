-- gatedisc.lua
-- Runs when the Gate Disk is used: stores the stage and place of the gate pad if one is active, or that there is
-- none, then lets the players vanish one after another and takes them to stage stagML11, the Main Lobby. The stored
-- place is where the return gate there leads.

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
-- g_GateOn is 1 while a gate pad is active; g_GateStage and g_GatePos are its stage and entrance, both set by
-- func.lua.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- No active pad: the return gate in the lobby stays closed.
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
-- i_fadewn01 covers the picture. The scene waits while an old copy is there, then until the new one is there and has
-- closed completely.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one for a party that comes by the gate.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

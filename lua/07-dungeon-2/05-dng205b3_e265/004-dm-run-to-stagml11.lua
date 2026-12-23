-- gatedisc.lua
-- When the Gate Disk is used, stops players and enemies, remembers the gate to return to if one is active (otherwise
-- none), lets the players vanish one after another and takes them to stage stagML11, the stage that this dungeon's
-- exit matz02.lua leads to as well.

-- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene below waits until
-- it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn is 1 when there is a gate to come back to; g_GateStage and g_GatePos are its stage and entrance. The
-- stage's func.lua sets g_GateStage and g_GatePos.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- No active gate: the Terminal's return gate stays closed.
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
-- The cover that closes over the picture comes 60 frames after the last player's turn: 20 were already added in the
-- loop, 40 more here.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Three waits: until no earlier cover is left, until the new one is there, and until it has closed (SQ_STCHANGELP).
-- Only then does the stage change.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is used for the arrival by Gate Disk; the ordinary exit matz02.lua uses entrance 0.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

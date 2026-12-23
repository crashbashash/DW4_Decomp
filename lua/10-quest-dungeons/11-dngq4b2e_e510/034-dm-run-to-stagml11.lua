-- gatedisc.lua
-- Runs when the Gate Disk is used. Stops players and enemies, stores the active gate as the place to return to (or
-- none), lets the players vanish one after another and takes them to the stage stagML11, entrance 3. Exit matz02.lua
-- leads to the same stage, by entrance 0.

-- -1: no scene is playing, but a shop or status window (SUBWND) is open. It is closed first, and the scene waits
-- until it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and everything that raises or lowers values, the helpful effects too.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn, g_GateStage and g_GatePos: is a gate active, its stage and entrance. They are set by func.lua, the
-- stage's library of helper functions.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- No active gate: the Terminal's return gate stays closed.
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- The first player vanishes after 40 frames, each further one 20 frames later (60 frames are a second).
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- i_fadewn01 covers the picture when a stage is left; SQ_STCHANGE01 is its closing movement.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- The three waits: until an earlier copy of the cover is gone, until the new one is there, and until it is fully
-- closed (SQ_STCHANGELP).
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Only now, with the picture covered, are the entrance and the next stage set.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

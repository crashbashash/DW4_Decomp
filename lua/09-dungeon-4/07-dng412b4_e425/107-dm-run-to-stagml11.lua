-- gatedisc.lua
-- Runs when the Gate Disk is used: stops players and enemies, clears the players' status effects and stores the gate
-- to return to, or that there is none. The players then leave one after another, the screen fades and stage stagML11
-- is loaded, to which the exit matz02.lua leads too. What place stagML11 is, the material here does not show.

-- -1: no scene is playing, but a shop or status window is open. It is closed, and the scene waits until it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and everything that raises or lowers values, the helpful effects too.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- g_GateOn, g_GateStage and g_GatePos are the stage's own globals: is there a gate to return to, its stage and its
-- entrance.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    -- No gate to return to: the Terminal's return gate is closed.
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- Delay in frames (60 are a second): each player leaves 20 frames after the one before.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- i_fadewn01 is the model that covers the picture when a stage is left; it comes after the last player has gone.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Three waits: until no older copy of the cover is there, until the new one is there, and until it has closed
-- (SQ_STCHANGELP).
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- The party arrives at entrance 3 of the next stage. Where that is in stagML11 is not known.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

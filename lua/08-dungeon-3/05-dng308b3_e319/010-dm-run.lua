-- gatedisc.lua
-- Runs when the Gate Disk is used: stops players and enemies, stores the gate to return to if one is switched on
-- (otherwise none), lets the players vanish one after another and takes them to stage stagML11, entrance 3. The
-- material here does not say which place stagML11 is; the exit script matz02.lua leads there too.

-- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene waits until it is
-- gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and everything that raises or lowers values, the helpful effects too.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- Where the Terminal's return gate will lead: to this stage's gate if it is switched on, otherwise the return gate is
-- closed.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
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
-- i_fadewn01 covers the picture when a stage is left: SQ_STCHANGE01 closes it, SQ_STCHANGELP means that it is closed.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Three waits: until an older copy of the cover is gone, until the new one is there, and until it has closed
-- completely.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Only behind the closed picture: choose entrance 3 and change the stage.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

-- gatedisc.lua
-- Runs when the Gate Disk is used: stops players and enemies, clears the players' status effects, stores the gate to
-- return to (or none), lets the players leave one after another and goes to stage stagML11. Many stages have their
-- own copy of such shared scripts; nothing shows that the Gate Disk can be used on the title screen.

-- -1 means that no scene is playing but a shop or status window is open. That window is closed first, and the scene
-- waits until it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and also everything that raises or lowers values, the helpful effects too.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- Sets where the Terminal's return gate leads: to the stage and entrance in g_GateStage and g_GatePos, or nowhere
-- (closed) if g_GateOn is not 1. func.lua sets these three.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- Frames before the first player leaves; each further player follows 20 frames (a third of a second) later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- After the last player has left, i_fadewn01 covers the picture. The scene waits until it is there and has closed
-- completely.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 of the next stage. In general 3 is the entrance for coming back by the return gate; where it lies in
-- stagML11 is not known here.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
-- stagML11 is where the Gate Disk takes the party. Which place the name stands for is not shown by this stage's
-- scripts.
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

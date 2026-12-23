-- gatedisc.lua
-- Runs when the Gate Disk is used: stores the gate to return to, or none if no gate is on, lets the players vanish
-- one after the other and takes everybody to stage stagML11, to the entrance for those who come by the return gate.

-- -1: no scene is playing, but a shop or status window is open. It is closed, and the scene waits until it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends sleep, stun, bind and poison, and also everything that raises or lowers values.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- Where the Terminal's return gate will lead: the stage and entrance held in g_GateStage and g_GatePos, or nowhere.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- In frames, 60 a second: the first player vanishes after 40, each further one 20 later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- i_fadewn01 covers the picture, 60 frames after the last player's turn: 20 added in the loop and 40 here.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Waits until no older cover is there, then until the new one has appeared, then until it has closed completely.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- Entrance 3 is the one for coming back by the return gate. stagML11 is also where the lobby exit matz00.lua leads.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

-- gatedisc.lua
-- Runs when a player uses the Gate Disk to leave the dungeon: stops players and enemies, stores where the Terminal's
-- return gate is to lead (or that it is closed), and plays a scene in which the players leave one after another and
-- the party goes to the Main Lobby (stagML11).

-- -1 means that no scene is playing but a shop or status window is open: it is closed first, and the scene waits
-- until it is gone.
if be:DMgetCount() == -1 then
    be:sd("SUBWND", nil, -1, "REMOVE")
    be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
end
be:sd("PLAYER", nil, -1, "OFCTRL")
be:sd("ENEMY", nil, -1, "OFCTRL")
-- Ends every status of the players, such as sleep or poison, and all raised or lowered values.
be:sd("PLAYER", nil, -1, "ALLCLEARSTATUS")
-- With g_GateOn at 1 the return gate will lead to stage g_GateStage, entrance g_GatePos; otherwise it is closed.
-- Where these are set is not shown here.
if g_GateOn == 1 then
    be:SYSsetGateStage(g_GateStage, g_GatePos)
else
    be:SYSsetGateStage("GateOff", -1)
end
local local_0
-- The first player leaves after 40 frames, each further one 20 frames later.
local offset = 40
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_EXIT", offset)
        offset = offset + 20
    end
end
-- i_fadewn01 covers the picture 40 frames after the last step of the count.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", offset + 40)
-- Three waits: until no older cover is there, until the new one is there, and until it has closed completely.
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
-- The party arrives at entrance 3, the number that usually stands for coming by the return gate.
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()

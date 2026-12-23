-- hit_n_recorderdng.lua
-- Runs when a player talks to the dungeon recorder, which is done by hitting it. If no scene is playing, it opens the
-- map of this floor with a cursor for each player and shows a message that the map is open. Flag 294 (map of floor 4
-- has been shown) is set, so that start.lua brings up the map at once on later visits.

-- Which copy of the recorder was hit, and by which player.
g_npcRamNo = be:MDLgetRamNo()
g_messPlayerNo = be:BLTgetShootRamNo()
if be:DMgetCount() == 0 then
    -- The recorder does not turn towards the player.
    be:MDLsetDMGTurn(0)
    be:MDLsetSeq("SQ_TALK")
    -- Hides the players' displays and stops the enemies and their groups while the message is shown.
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:sd("GENERATER", nil, -1, "ONFREEZE")
    local playerName = be:SYSgetPlayerName(g_messPlayerNo)
    -- The player who talks is made to stand and all players are held still at once. The scene, when it starts, first
    -- waits until the talking player stands.
    be:sd("MODELCTRL", playerName, g_messPlayerNo, "SQ_WAIT", 0)
    be:DMchkSD("PLAYER", playerName, g_messPlayerNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    mswk65022 = "TALKFONT01/font00/I<9>"
    -- Remembers that the map of floor 4 has been shown; start.lua asks for it.
    be:FLGset(294, 1)
    -- The map and the cursors are only made if they are not there yet. Nothing here takes them away again.
    if be:MDLisLive("j_map309b4", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map309b4", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
    funcOpenMessage("mess", "n_recorderdng")
    funcOneMessage(mswk65022)
    funcCloseMessage("mess", "n_recorderdng")
    -- Waits until the recorder is back in its waiting sequence, then lets the enemy groups go on.
    be:DMchkSD("MODELCTRL", "n_recorderdng", g_npcRamNo, "ISSEQNAME", "SQ_WAIT", "==0")
    be:DMsetSD("GENERATER", nil, -1, "OFFREEZE")
    be:DMrun()
else
    -- A scene is already playing: the hit does nothing, and the recorder does not turn.
    be:MDLsetDMGTurn(0)
end

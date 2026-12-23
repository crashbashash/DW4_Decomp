-- quest01end.lua
-- Ends the quest Barbarian Cave without a talk: clears flags 409 and 424 (quest act in progress), 376 (quest under
-- way: Barbarian Cave) and 571 (quest act in progress), and powers the lobby device g_cytrerp2 on again.
-- quest01stop.lua clears the same flags but lets the quest giver say a line. Which script calls this one is not
-- known.
be:FLGset(409, 0)
be:FLGset(376, 0)
-- While flag 571 (quest act in progress) is on, the first Digi-Elf (n_digilff 0), the Call Keeper, does not offer to
-- call friends.
be:FLGset(571, 0)
-- While 424 is on, the exit to stage stagML02 (mate01.lua) is closed and start.lua leaves g_cytrerp2 without power.
be:FLGset(424, 0)
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")

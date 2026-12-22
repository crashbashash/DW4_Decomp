-- quest01end.lua
-- Ends the quest Barbarian Cave without a talk: clears flag 409 (quest act in progress), flag 376 (quest under way:
-- Barbarian Cave) and flags 571 and 424, and powers the lobby device g_cytrerp2 on again.
be:FLGset(409, 0)
be:FLGset(376, 0)
be:FLGset(571, 0)
be:FLGset(424, 0)
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")

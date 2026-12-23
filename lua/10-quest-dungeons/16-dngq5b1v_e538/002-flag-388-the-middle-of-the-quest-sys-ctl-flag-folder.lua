-- itemchange.lua
-- Carries out an item trade without any message: takes the wanted item (g_SItem...) from player 1, gives him the
-- offered one (g_TItem...) and sets flag 388, the middle of the quest Trader Hall. The four globals must be set
-- beforehand. Which script calls it is not known; the traders here have numbered versions of their own, such as
-- itemchange2.lua.

-- g_SItemDB is the table of the item given away, g_SItemID its row. impItem: one of the party's 12 key items.
if g_SItemDB == "impItem" then
    be:SYSctlFlagFolder("CLR", g_SItemID)
-- conItem: a disk; one of them is taken from player 1, who has number 0.
elseif g_SItemDB == "conItem" then
    be:SYSctlDiskFolder("CLR", 0, g_SItemID, 1)
else
    -- Any other table: equipment such as weapons and armor. The last two zeros are revision and sockets.
    be:SYSctlDeviceFolder("CLR", 0, g_SItemDB, g_SItemID, 0, 0)
end
-- The same three kinds for the item received. Whether the folder is full is not checked here.
if g_TItemDB == "impItem" then
    be:SYSctlFlagFolder("SET", g_TItemID)
elseif g_TItemDB == "conItem" then
    be:SYSctlDiskFolder("SET", 0, g_TItemID, 1)
else
    be:SYSctlDeviceFolder("SET", 0, g_TItemDB, g_TItemID, 0, 0)
end
-- The middle of the quest Trader Hall. No script of this stage asks for it.
be:FLGset(388, 1)

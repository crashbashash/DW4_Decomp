-- itemchange154.lua
-- Carries out the trade the player agreed to in BlackWarGreymon's talk: takes the wanted item from player 1, gives
-- the offered one and sets flag 388 (the middle of the quest Trader Hall; no script of this stage asks for it). If
-- the item is still equipped he says so and nothing is traded. Then the talk closes.
local skip
-- The talk script has set g_SItem... (what the player gives) and g_TItem... (what he gets). "impItem" is a key item.
if g_SItemDB == "impItem" then
    -- Equipment folder full: the key item is kept, and the talk closes without any explanation.
    if be:SYSctlDeviceFolder("ISMAX", 0, nil, 0, 0, 0) == 1 then
        skip = 1
    else
        be:SYSctlFlagFolder("CLR", g_SItemID)
    end
-- "conItem" is a disk, one is taken. Any other name is a table of equipment, such as "weapon" or "armor2".
elseif g_SItemDB == "conItem" then
    be:SYSctlDiskFolder("CLR", 0, g_SItemID, 1)
-- 0: the item could not be taken. BlackWarGreymon says it is still equipped and asks to come back with it unequipped.
elseif be:SYSctlDeviceFolder("CLR", 0, g_SItemDB, g_SItemID, 0, 0) == 0 then
    skip = 1
    mswk61982 = "TALKFONT02/font00/I<22>"
    funcOneMessage(mswk61982)
    mswk61983 = "TALKFONT02/font00/I<23>"
    funcOneMessage(mswk61983)
end
-- The item is taken: give the offered one, by the same three kinds.
if skip ~= 1 then
    if g_TItemDB == "impItem" then
        be:SYSctlFlagFolder("SET", g_TItemID)
    elseif g_TItemDB == "conItem" then
        be:SYSctlDiskFolder("SET", 0, g_TItemID, 1)
    else
        be:SYSctlDeviceFolder("SET", 0, g_TItemDB, g_TItemID, 0, 0)
    end
    be:FLGset(388, 1)
end
funcCloseMessage("talk", "n_bwargrey", "BLウォーグレイモン")
be:DMrun()

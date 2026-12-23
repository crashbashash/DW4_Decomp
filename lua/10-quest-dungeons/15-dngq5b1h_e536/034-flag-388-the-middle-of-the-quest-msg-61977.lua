-- itemchange116.lua
-- Carries out a trade with PrinceMamemon once the player has accepted it in his talk: takes the asked item, gives
-- player 1 the offered one and sets flag 388 (the middle of the quest Trader Hall; no script of this stage asks for
-- it). If the item is still equipped, he says so in three pages and nothing changes hands.
local skip
-- The trader's talk has put the asked item into g_SItemDB and g_SItemID, the offered one into g_TItemDB and
-- g_TItemID. impItem is a key item of the party.
if g_SItemDB == "impItem" then
    -- A key item frees no place among the equipment: if player 1's folder is full, the trade is dropped without a
    -- word and the window closes.
    if be:SYSctlDeviceFolder("ISMAX", 0, nil, 0, 0, 0) == 1 then
        skip = 1
    else
        be:SYSctlFlagFolder("CLR", g_SItemID)
    end
-- conItem is a disk; any other name is a table of equipment (weapon, armor1, armor2).
elseif g_SItemDB == "conItem" then
    be:SYSctlDiskFolder("CLR", 0, g_SItemID, 1)
-- 0: the item could not be taken, because player 1 still wears it. He says so.
elseif be:SYSctlDeviceFolder("CLR", 0, g_SItemDB, g_SItemID, 0, 0) == 0 then
    skip = 1
    mswk61977 = "TALKFONT02/font00/I<17>"
    funcOneMessage(mswk61977)
    mswk61978 = "TALKFONT02/font00/I<18>"
    funcOneMessage(mswk61978)
    mswk61979 = "TALKFONT02/font00/I<19>"
    funcOneMessage(mswk61979)
end
-- The asked item is gone: give the offered one, to the party's key items, the disks or the equipment.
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
funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
be:DMrun()

-- itemchange116.lua
-- Carries out an item trade with PrinceMamemon, run by the scene of his talk when the player accepts. Takes the
-- wanted item (g_SItem...) from the first player, gives the offered one (g_TItem...) and sets flag 388 (the middle of
-- the quest Trader Hall), which no script of this stage asks for. If the item is still equipped, he calls the trade
-- off.
local skip
-- The talk has set these variables. impItem is a key item of the party, conItem a disk; other values are tables of
-- weapons or armor.
if g_SItemDB == "impItem" then
    -- The device folder is full: no trade, and no message either. A key item given away frees no place in that
    -- folder.
    if be:SYSctlDeviceFolder("ISMAX", 0, nil, 0, 0, 0) == 1 then
        skip = 1
    else
        be:SYSctlFlagFolder("CLR", g_SItemID)
    end
elseif g_SItemDB == "conItem" then
    be:SYSctlDiskFolder("CLR", 0, g_SItemID, 1)
-- The weapon or armor could not be taken: three messages say that it is still equipped and that the trade is off.
elseif be:SYSctlDeviceFolder("CLR", 0, g_SItemDB, g_SItemID, 0, 0) == 0 then
    skip = 1
    mswk61977 = "TALKFONT02/font00/I<17>"
    funcOneMessage(mswk61977)
    mswk61978 = "TALKFONT02/font00/I<18>"
    funcOneMessage(mswk61978)
    mswk61979 = "TALKFONT02/font00/I<19>"
    funcOneMessage(mswk61979)
end
-- The wanted item is gone: give the offered one, by the same three kinds.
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

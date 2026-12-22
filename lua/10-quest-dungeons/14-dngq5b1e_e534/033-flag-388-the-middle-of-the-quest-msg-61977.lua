-- itemchange116.lua
-- Carries out a trade with PrinceMamemon: takes the player's item, gives the new one and sets flag 388 (the middle of
-- the quest Trader Hall). If the item cannot be taken he says so; if key item trades find the folder full, the talk
-- just closes.
local skip
if g_SItemDB == "impItem" then
    if be:SYSctlDeviceFolder("ISMAX", 0, nil, 0, 0, 0) == 1 then
        skip = 1
    else
        be:SYSctlFlagFolder("CLR", g_SItemID)
    end
elseif g_SItemDB == "conItem" then
    be:SYSctlDiskFolder("CLR", 0, g_SItemID, 1)
elseif be:SYSctlDeviceFolder("CLR", 0, g_SItemDB, g_SItemID, 0, 0) == 0 then
    skip = 1
    mswk61977 = "TALKFONT02/font00/I<17>"
    funcOneMessage(mswk61977)
    mswk61978 = "TALKFONT02/font00/I<18>"
    funcOneMessage(mswk61978)
    mswk61979 = "TALKFONT02/font00/I<19>"
    funcOneMessage(mswk61979)
end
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

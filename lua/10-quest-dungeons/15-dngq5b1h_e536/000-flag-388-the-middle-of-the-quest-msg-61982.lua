-- itemchange154.lua
-- Carries out a trade with BlackWarGreymon: takes the asked item from the first player, gives the offered one and
-- sets flag 388 (the middle of the quest Trader Hall). If the item cannot be taken, there is no trade; the talk
-- window closes either way.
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
    mswk61982 = "TALKFONT02/font00/I<22>"
    funcOneMessage(mswk61982)
    mswk61983 = "TALKFONT02/font00/I<23>"
    funcOneMessage(mswk61983)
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
funcCloseMessage("talk", "n_bwargrey", "BLウォーグレイモン")
be:DMrun()

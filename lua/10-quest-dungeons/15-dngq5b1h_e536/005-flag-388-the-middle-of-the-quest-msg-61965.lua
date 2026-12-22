-- itemchange59.lua
-- Carries out a trade with Veemon: takes the asked item from the first player, gives the offered one and sets flag
-- 388 (the middle of the quest Trader Hall). With a full folder in a key item's trade, or no item to take, two pages
-- are shown instead.
local skip
if g_SItemDB == "impItem" then
    if be:SYSctlDeviceFolder("ISMAX", 0, nil, 0, 0, 0) == 1 then
        mswk61965 = "TALKFONT02/font00/I<38>"
        funcOneMessage(mswk61965)
        mswk61966 = "TALKFONT02/font00/I<39>"
        funcOneMessage(mswk61966)
        skip = 1
    else
        be:SYSctlFlagFolder("CLR", g_SItemID)
    end
elseif g_SItemDB == "conItem" then
    be:SYSctlDiskFolder("CLR", 0, g_SItemID, 1)
elseif be:SYSctlDeviceFolder("CLR", 0, g_SItemDB, g_SItemID, 0, 0) == 0 then
    skip = 1
    mswk61967 = "TALKFONT02/font00/I<40>"
    funcOneMessage(mswk61967)
    mswk61968 = "TALKFONT02/font00/I<41>"
    funcOneMessage(mswk61968)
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
funcCloseMessage("talk", "n_vmon", "ブイモン")
be:DMrun()

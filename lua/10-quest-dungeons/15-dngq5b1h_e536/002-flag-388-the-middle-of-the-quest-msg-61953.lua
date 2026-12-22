-- itemchange2.lua
-- Carries out a trade with Agumon: takes the asked item from the first player, gives the offered one and sets flag
-- 388 (the middle of the quest Trader Hall). If the folder is full for a key item's trade, or the item cannot be
-- taken, he only says so.
local skip
if g_SItemDB == "impItem" then
    if be:SYSctlDeviceFolder("ISMAX", 0, nil, 0, 0, 0) == 1 then
        mswk61953 = "TALKFONT02/font00/I<26>"
        funcOneMessage(mswk61953)
        mswk61954 = "TALKFONT02/font00/I<27>"
        funcOneMessage(mswk61954)
        skip = 1
    else
        be:SYSctlFlagFolder("CLR", g_SItemID)
    end
elseif g_SItemDB == "conItem" then
    be:SYSctlDiskFolder("CLR", 0, g_SItemID, 1)
elseif be:SYSctlDeviceFolder("CLR", 0, g_SItemDB, g_SItemID, 0, 0) == 0 then
    skip = 1
    mswk61955 = "TALKFONT02/font00/I<28>"
    funcOneMessage(mswk61955)
    mswk61956 = "TALKFONT02/font00/I<29>"
    funcOneMessage(mswk61956)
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
funcCloseMessage("talk", "n_agumon", "アグモン")
be:DMrun()

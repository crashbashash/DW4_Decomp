-- itemchange40.lua
-- Carries out an item trade with Dorumon: takes the wanted item, gives the offered one and sets flag 388 (the middle
-- of the quest Trader Hall). If the folder is full when a key item is traded in, or the item cannot be taken, he only
-- shows a message.
local skip
if g_SItemDB == "impItem" then
    if be:SYSctlDeviceFolder("ISMAX", 0, nil, 0, 0, 0) == 1 then
        mswk61961 = "TALKFONT02/font00/I<34>"
        funcOneMessage(mswk61961)
        mswk61962 = "TALKFONT02/font00/I<35>"
        funcOneMessage(mswk61962)
        skip = 1
    else
        be:SYSctlFlagFolder("CLR", g_SItemID)
    end
elseif g_SItemDB == "conItem" then
    be:SYSctlDiskFolder("CLR", 0, g_SItemID, 1)
elseif be:SYSctlDeviceFolder("CLR", 0, g_SItemDB, g_SItemID, 0, 0) == 0 then
    skip = 1
    mswk61963 = "TALKFONT02/font00/I<36>"
    funcOneMessage(mswk61963)
    mswk61964 = "TALKFONT02/font00/I<37>"
    funcOneMessage(mswk61964)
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
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()

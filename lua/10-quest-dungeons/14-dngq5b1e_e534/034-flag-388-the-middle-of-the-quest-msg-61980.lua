-- itemchange135.lua
-- Carries out the trade agreed with WereGarurumon: takes the player's item, gives the new one and sets flag 388 (the
-- middle of the quest Trader Hall). Nothing is swapped if the item cannot be taken, or if a key item is offered while
-- the folder is full.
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
    mswk61980 = "TALKFONT02/font00/I<20>"
    funcOneMessage(mswk61980)
    mswk61981 = "TALKFONT02/font00/I<21>"
    funcOneMessage(mswk61981)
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
funcCloseMessage("talk", "n_weregaru", "ワーガルルモン")
be:DMrun()

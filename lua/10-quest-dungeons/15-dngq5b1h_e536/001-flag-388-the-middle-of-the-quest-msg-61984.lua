-- itemchange173.lua
-- Carries out the trade the player accepted in PrinceMamemon's talk: takes the asked item from the first player,
-- gives the offered one and sets flag 388 (the middle of the quest Trader Hall), which no script of this stage asks
-- for. If the item is still equipped he says so in two pages; if a key item is asked and the equipment folder is
-- full, the trade is dropped silently.
local skip
-- The talk script has set g_SItemDB and g_SItemID (what he takes) and g_TItemDB and g_TItemID (what he gives).
-- impItem is a key item of the party.
if g_SItemDB == "impItem" then
    -- The first player's equipment folder is full: the trade is dropped without any message.
    if be:SYSctlDeviceFolder("ISMAX", 0, nil, 0, 0, 0) == 1 then
        skip = 1
    else
        be:SYSctlFlagFolder("CLR", g_SItemID)
    end
-- conItem is a disk; one of them is taken.
elseif g_SItemDB == "conItem" then
    be:SYSctlDiskFolder("CLR", 0, g_SItemID, 1)
-- Weapons and armor: 0 means it could not be taken. He says in two pages that it is still equipped.
elseif be:SYSctlDeviceFolder("CLR", 0, g_SItemDB, g_SItemID, 0, 0) == 0 then
    skip = 1
    mswk61984 = "TALKFONT02/font00/I<24>"
    funcOneMessage(mswk61984)
    mswk61985 = "TALKFONT02/font00/I<25>"
    funcOneMessage(mswk61985)
end
-- Only when the item was taken: give the offered one, by the same three kinds.
if skip ~= 1 then
    if g_TItemDB == "impItem" then
        be:SYSctlFlagFolder("SET", g_TItemID)
    elseif g_TItemDB == "conItem" then
        be:SYSctlDiskFolder("SET", 0, g_TItemID, 1)
    else
        be:SYSctlDeviceFolder("SET", 0, g_TItemDB, g_TItemID, 0, 0)
    end
    -- The middle of the quest Trader Hall: a trade has been made.
    be:FLGset(388, 1)
end
funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
be:DMrun()

-- n_bwargrey_00v.lua
-- BlackWarGreymon's trade talk on very hard difficulty, started by hit_n_bwargrey.lua when a player speaks to him. He
-- offers a fixed weapon or armor for the first of three things the first player has: two weapons and one armor. If
-- the player accepts, itemchange154.lua, his own trade script, swaps the items; with nothing to trade he only talks.
g_SItemDB = 0
funcOpenMessage("talk", "n_bwargrey", "BLウォーグレイモン")
-- Bone Blade delta for Doom Bringer epsilon (called Death Bringer in the talk). The 0 after IS is the first player:
-- only his folder is searched.
if be:SYSctlDeviceFolder("IS", 0, "weapon", 128, 0, 0) == 1 then
    mswk61701 = "TALKFONT02/font00/I<167>"
    funcOneMessage(mswk61701)
    mswk61702 = "TALKFONT02/font00/I<168>"
    funcOneMessage(mswk61702)
    -- For the trade script: g_SItem... is what he takes, g_TItem... what he gives. DB is the table, ID the row in it.
    g_SItemDB = "weapon"
    g_SItemID = 128
    g_TItemDB = "weapon"
    g_TItemID = 149
-- Wizard Core alpha for Dbl Rapier epsilon. The table armor1 holds the Cores.
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 15, 0, 0) == 1 then
    mswk61703 = "TALKFONT02/font00/I<169>"
    funcOneMessage(mswk61703)
    mswk61704 = "TALKFONT02/font00/I<170>"
    funcOneMessage(mswk61704)
    g_SItemDB = "armor1"
    g_SItemID = 15
    g_TItemDB = "weapon"
    g_TItemID = 154
-- Long Sword epsilon for Resist Board gamma. The table armor2 holds the Boards.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 29, 0, 0) == 1 then
    mswk61705 = "TALKFONT02/font00/I<171>"
    funcOneMessage(mswk61705)
    mswk61706 = "TALKFONT02/font00/I<172>"
    funcOneMessage(mswk61706)
    g_SItemDB = "weapon"
    g_SItemID = 29
    g_TItemDB = "armor2"
    g_TItemID = 41
-- Never reached: the same test as the branch above. So the BIT Board gamma is never offered here.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 29, 0, 0) == 1 then
    mswk61707 = "TALKFONT02/font00/I<171>"
    funcOneMessage(mswk61707)
    mswk61708 = "TALKFONT02/font00/I<173>"
    funcOneMessage(mswk61708)
    g_SItemDB = "weapon"
    g_SItemID = 29
    g_TItemDB = "armor2"
    g_TItemID = 35
-- Nothing he wants: two pages, and the talk is over.
else
    mswk61709 = "TALKFONT02/font00/I<174>"
    funcOneMessage(mswk61709)
    mswk61710 = "TALKFONT02/font00/I<175>"
    funcOneMessage(mswk61710)
    funcCloseMessage("talk", "n_bwargrey", "BLウォーグレイモン")
end
-- Something was found (still 0 otherwise): let the player accept or refuse.
if g_SItemDB ~= 0 then
    mswk61711 = "TALKFONT02/font01/I<71>"
    mswk61712 = "TALKFONT02/font02/I<72>"
    mswk61713 = "TALKFONT02/font00/I<176>"
    mswk61714 = "TALKFONT02/font00/I<177>"
    funcChoiceMessage(mswk61711, mswk61712)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: one page, then the trade script swaps the items and closes the window.
    be:DMcase(0)
    funcOneMessage(mswk61713)
    be:DMsetLua("itemchange154.lua")
    -- Refused: nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61714)
    funcCloseMessage("talk", "n_bwargrey", "BLウォーグレイモン")
    be:DMswtEnd()
end
be:DMrun()

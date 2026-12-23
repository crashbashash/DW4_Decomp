-- n_bwargrey_00v.lua
-- BlackWarGreymon's trade talk on the highest difficulty (v = very hard), started by hit_n_bwargrey.lua when a player
-- hits, that is addresses, him. He offers a fixed weapon or armor for the first of three items that player 1 carries.
-- If the player accepts, itemchange154.lua carries out the trade; with nothing to trade he only talks.

-- g_SItem... is the item he wants and takes, g_TItem... the one he gives (table and row). The exchange script reads
-- them. 0 means no trade was found.
g_SItemDB = 0
funcOpenMessage("talk", "n_bwargrey", "BLウォーグレイモン")
if be:SYSctlDeviceFolder("IS", 0, "weapon", 128, 0, 0) == 1 then
    -- Wants Bone Blade delta, gives Doom Bringer epsilon (called Death Bringer in the talk).
    mswk61701 = "TALKFONT02/font00/I<167>"
    funcOneMessage(mswk61701)
    mswk61702 = "TALKFONT02/font00/I<168>"
    funcOneMessage(mswk61702)
    g_SItemDB = "weapon"
    g_SItemID = 128
    g_TItemDB = "weapon"
    g_TItemID = 149
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 15, 0, 0) == 1 then
    -- Wants Wizard Core alpha (armor1 holds the Cores), gives Dbl Rapier epsilon.
    mswk61703 = "TALKFONT02/font00/I<169>"
    funcOneMessage(mswk61703)
    mswk61704 = "TALKFONT02/font00/I<170>"
    funcOneMessage(mswk61704)
    g_SItemDB = "armor1"
    g_SItemID = 15
    g_TItemDB = "weapon"
    g_TItemID = 154
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 29, 0, 0) == 1 then
    -- Wants Long Sword epsilon, gives Resist Board gamma (armor2 holds the Boards).
    mswk61705 = "TALKFONT02/font00/I<171>"
    funcOneMessage(mswk61705)
    mswk61706 = "TALKFONT02/font00/I<172>"
    funcOneMessage(mswk61706)
    g_SItemDB = "weapon"
    g_SItemID = 29
    g_TItemDB = "armor2"
    g_TItemID = 41
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 29, 0, 0) == 1 then
    -- Never reached: the test is the same as the one before. It would have given BIT Board gamma for the same Long
    -- Sword epsilon.
    mswk61707 = "TALKFONT02/font00/I<171>"
    funcOneMessage(mswk61707)
    mswk61708 = "TALKFONT02/font00/I<173>"
    funcOneMessage(mswk61708)
    g_SItemDB = "weapon"
    g_SItemID = 29
    g_TItemDB = "armor2"
    g_TItemID = 35
else
    -- Player 1 has none of the items: two pages, and the talk ends.
    mswk61709 = "TALKFONT02/font00/I<174>"
    funcOneMessage(mswk61709)
    mswk61710 = "TALKFONT02/font00/I<175>"
    funcOneMessage(mswk61710)
    funcCloseMessage("talk", "n_bwargrey", "BLウォーグレイモン")
end
-- A trade was found: the player accepts (first line) or declines (second line).
if g_SItemDB ~= 0 then
    mswk61711 = "TALKFONT02/font01/I<71>"
    mswk61712 = "TALKFONT02/font02/I<72>"
    mswk61713 = "TALKFONT02/font00/I<176>"
    mswk61714 = "TALKFONT02/font00/I<177>"
    funcChoiceMessage(mswk61711, mswk61712)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    be:DMcase(0)
    funcOneMessage(mswk61713)
    -- The exchange script for BlackWarGreymon: takes the one item, gives the other and sets flag 388 (the middle of
    -- the quest Trader Hall).
    be:DMsetLua("itemchange154.lua")
    be:DMcase(1)
    funcOneMessage(mswk61714)
    funcCloseMessage("talk", "n_bwargrey", "BLウォーグレイモン")
    be:DMswtEnd()
end
be:DMrun()

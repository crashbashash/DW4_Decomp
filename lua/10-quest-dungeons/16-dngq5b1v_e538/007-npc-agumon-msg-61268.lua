-- n_agumon_00h.lua
-- Trade talk of the first Agumon (copy 0) on the middle difficulty, run when a player hits, that is addresses, him.
-- He offers a fixed weapon or armor for the first thing on his list that player 1 carries: the Strange Figurine (key
-- item 11), one of seven weapons or an armor. If accepted, itemchange2 swaps the items and sets flag 388 (the middle
-- of the quest Trader Hall); without a fitting item he only talks.

-- 0 means nothing to trade. g_SItemDB and g_SItemID are the table and row of the item he wants, g_TItemDB and
-- g_TItemID those of the item he gives.
g_SItemDB = 0
funcOpenMessage("talk", "n_agumon", "アグモン")
-- Key item 11, the Strange Figurine, for the weapon Crusher alpha.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61268 = "TALKFONT02/font00/I<51>"
    funcOneMessage(mswk61268)
    mswk61269 = "TALKFONT02/font00/I<52>"
    funcOneMessage(mswk61269)
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 10
-- From here on the folder of player 1 is searched; the first hit counts. Denji Prince alpha for Bone Blade gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 85, 0, 0) == 1 then
    mswk61270 = "TALKFONT02/font00/I<53>"
    funcOneMessage(mswk61270)
    mswk61271 = "TALKFONT02/font00/I<54>"
    funcOneMessage(mswk61271)
    g_SItemDB = "weapon"
    g_SItemID = 85
    g_TItemDB = "weapon"
    g_TItemID = 127
-- Hekatoncheir alpha for Kamikiri Maru gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 110, 0, 0) == 1 then
    mswk61272 = "TALKFONT02/font00/I<55>"
    funcOneMessage(mswk61272)
    mswk61273 = "TALKFONT02/font00/I<56>"
    funcOneMessage(mswk61273)
    g_SItemDB = "weapon"
    g_SItemID = 110
    g_TItemDB = "weapon"
    g_TItemID = 77
-- Tri-edge alpha for Long Sword beta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 135, 0, 0) == 1 then
    mswk61274 = "TALKFONT02/font00/I<57>"
    funcOneMessage(mswk61274)
    mswk61275 = "TALKFONT02/font00/I<58>"
    funcOneMessage(mswk61275)
    g_SItemDB = "weapon"
    g_SItemID = 135
    g_TItemDB = "weapon"
    g_TItemID = 26
-- Sword Break alpha for the armor Bolt Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 235, 0, 0) == 1 then
    mswk61276 = "TALKFONT02/font00/I<59>"
    funcOneMessage(mswk61276)
    mswk61277 = "TALKFONT02/font00/I<60>"
    funcOneMessage(mswk61277)
    g_SItemDB = "weapon"
    g_SItemID = 235
    g_TItemDB = "armor2"
    g_TItemID = 15
-- Apocalypse alpha for the armor Fire Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 160, 0, 0) == 1 then
    mswk61278 = "TALKFONT02/font00/I<61>"
    funcOneMessage(mswk61278)
    mswk61279 = "TALKFONT02/font00/I<62>"
    funcOneMessage(mswk61279)
    g_SItemDB = "weapon"
    g_SItemID = 160
    g_TItemDB = "armor2"
    g_TItemID = 9
-- The armor Astral Core alpha for the weapon Omega Raptor alpha (called Death Raptor alpha in the talk).
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 12, 0, 0) == 1 then
    mswk61280 = "TALKFONT02/font00/I<63>"
    funcOneMessage(mswk61280)
    mswk61281 = "TALKFONT02/font00/I<64>"
    funcOneMessage(mswk61281)
    g_SItemDB = "armor1"
    g_SItemID = 12
    g_TItemDB = "weapon"
    g_TItemID = 220
-- Dbl Axe beta for Long Sword delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 101, 0, 0) == 1 then
    mswk61282 = "TALKFONT02/font00/I<65>"
    funcOneMessage(mswk61282)
    mswk61283 = "TALKFONT02/font00/I<66>"
    funcOneMessage(mswk61283)
    g_SItemDB = "weapon"
    g_SItemID = 101
    g_TItemDB = "weapon"
    g_TItemID = 28
-- Fang Smasher beta (called Blood Horn beta in the talk) for Grand Blade delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 116, 0, 0) == 1 then
    mswk61284 = "TALKFONT02/font00/I<67>"
    funcOneMessage(mswk61284)
    mswk61285 = "TALKFONT02/font00/I<68>"
    funcOneMessage(mswk61285)
    g_SItemDB = "weapon"
    g_SItemID = 116
    g_TItemDB = "weapon"
    g_TItemID = 228
-- Nothing on the list: he is not interested, and the talk ends.
else
    mswk61286 = "TALKFONT02/font00/I<69>"
    funcOneMessage(mswk61286)
    mswk61287 = "TALKFONT02/font00/I<70>"
    funcOneMessage(mswk61287)
    funcCloseMessage("talk", "n_agumon", "アグモン")
end
-- Something was found: the player chooses whether to trade.
if g_SItemDB ~= 0 then
    mswk61288 = "TALKFONT02/font01/I<71>"
    mswk61289 = "TALKFONT02/font02/I<72>"
    mswk61290 = "TALKFONT02/font00/I<73>"
    mswk61291 = "TALKFONT02/font00/I<74>"
    funcChoiceMessage(mswk61288, mswk61289)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Yes: thanks, then itemchange2 carries out the trade. The window is not closed here.
    be:DMcase(0)
    funcOneMessage(mswk61290)
    be:DMsetLua("itemchange2.lua")
    -- No: he regrets it and the window closes.
    be:DMcase(1)
    funcOneMessage(mswk61291)
    funcCloseMessage("talk", "n_agumon", "アグモン")
    be:DMswtEnd()
end
be:DMrun()

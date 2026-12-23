-- n_agumon_00h.lua
-- Trade talk of the first Agumon (copy 0) on hard difficulty, started by hit_n_agumon.lua when a player speaks to
-- him. He offers a fixed weapon or armor for the first thing on his list that the first player has: key item 11 (the
-- Offering, or Strange Figurine), seven weapons or one armor. If the player accepts, itemchange2.lua swaps the items;
-- with nothing to trade he only talks.
g_SItemDB = 0
funcOpenMessage("talk", "n_agumon", "アグモン")
-- Key item 11, the Offering (or Strange Figurine), for a Crusher alpha. Only the first match of the list is offered.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61268 = "TALKFONT02/font00/I<51>"
    funcOneMessage(mswk61268)
    mswk61269 = "TALKFONT02/font00/I<52>"
    funcOneMessage(mswk61269)
    -- For the trade script: g_SItem... is what he takes, g_TItem... what he gives. DB is the table, ID the row in it.
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 10
-- Denji Prince alpha for Bone Blade gamma. The 0 after IS is the first player: only his folder is searched.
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
-- Sword Break alpha for Bolt Board alpha. The table armor2 holds the Boards.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 235, 0, 0) == 1 then
    mswk61276 = "TALKFONT02/font00/I<59>"
    funcOneMessage(mswk61276)
    mswk61277 = "TALKFONT02/font00/I<60>"
    funcOneMessage(mswk61277)
    g_SItemDB = "weapon"
    g_SItemID = 235
    g_TItemDB = "armor2"
    g_TItemID = 15
-- Apocalypse alpha for Fire Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 160, 0, 0) == 1 then
    mswk61278 = "TALKFONT02/font00/I<61>"
    funcOneMessage(mswk61278)
    mswk61279 = "TALKFONT02/font00/I<62>"
    funcOneMessage(mswk61279)
    g_SItemDB = "weapon"
    g_SItemID = 160
    g_TItemDB = "armor2"
    g_TItemID = 9
-- Astral Core alpha for Omega Raptor alpha (called Death Raptor in the talk). The table armor1 holds the Cores.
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
-- Fang Smasher beta (called Blood Horn in the talk) for Grand Blade delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 116, 0, 0) == 1 then
    mswk61284 = "TALKFONT02/font00/I<67>"
    funcOneMessage(mswk61284)
    mswk61285 = "TALKFONT02/font00/I<68>"
    funcOneMessage(mswk61285)
    g_SItemDB = "weapon"
    g_SItemID = 116
    g_TItemDB = "weapon"
    g_TItemID = 228
-- Nothing he wants: two pages, and the talk is over.
else
    mswk61286 = "TALKFONT02/font00/I<69>"
    funcOneMessage(mswk61286)
    mswk61287 = "TALKFONT02/font00/I<70>"
    funcOneMessage(mswk61287)
    funcCloseMessage("talk", "n_agumon", "アグモン")
end
-- Something was found (still 0 otherwise): let the player accept or refuse.
if g_SItemDB ~= 0 then
    mswk61288 = "TALKFONT02/font01/I<71>"
    mswk61289 = "TALKFONT02/font02/I<72>"
    mswk61290 = "TALKFONT02/font00/I<73>"
    mswk61291 = "TALKFONT02/font00/I<74>"
    funcChoiceMessage(mswk61288, mswk61289)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: he thanks, then the trade script swaps the items and closes the window.
    be:DMcase(0)
    funcOneMessage(mswk61290)
    be:DMsetLua("itemchange2.lua")
    -- Refused: nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61291)
    funcCloseMessage("talk", "n_agumon", "アグモン")
    be:DMswtEnd()
end
be:DMrun()

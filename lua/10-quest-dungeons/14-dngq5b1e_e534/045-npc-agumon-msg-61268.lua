-- n_agumon_00h.lua
-- Trade talk of the first Agumon (number 0) on the middle difficulty, started when a player hits him. He offers a
-- fixed weapon or armor for the first thing on his list that is found: the Strange Figurine, one of seven weapons or
-- an armor. If the player agrees, itemchange2 swaps the two items and sets flag 388 (the middle of the quest Trader
-- Hall); with nothing to trade he only talks.

-- 0 means nothing to trade. g_SItemDB and g_SItemID name what the player gives (table and row), g_TItemDB and
-- g_TItemID what he gets.
g_SItemDB = 0
funcOpenMessage("talk", "n_agumon", "アグモン")
-- Key item 11 is the Strange Figurine. He offers a Crusher alpha for it.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61268 = "TALKFONT02/font00/I<51>"
    funcOneMessage(mswk61268)
    mswk61269 = "TALKFONT02/font00/I<52>"
    funcOneMessage(mswk61269)
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 10
-- Denji Prince alpha for Bone Blade gamma. Only the folder of player 1 (number 0) is searched, here and below.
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
-- The armor Astral Core alpha for Omega Raptor alpha (weapon 220; the talk calls it Death Raptor alpha).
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
-- Fang Smasher beta (weapon 116; the talk calls it Blood Horn beta) for Grand Blade delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 116, 0, 0) == 1 then
    mswk61284 = "TALKFONT02/font00/I<67>"
    funcOneMessage(mswk61284)
    mswk61285 = "TALKFONT02/font00/I<68>"
    funcOneMessage(mswk61285)
    g_SItemDB = "weapon"
    g_SItemID = 116
    g_TItemDB = "weapon"
    g_TItemID = 228
-- Nothing he wants: he says so and the talk ends.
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
    -- Yes: he gives thanks, then itemchange2 swaps the items named in the g_ variables.
    be:DMcase(0)
    funcOneMessage(mswk61290)
    be:DMsetLua("itemchange2.lua")
    -- No: he is sorry about it and the window closes.
    be:DMcase(1)
    funcOneMessage(mswk61291)
    funcCloseMessage("talk", "n_agumon", "アグモン")
    be:DMswtEnd()
end
be:DMrun()

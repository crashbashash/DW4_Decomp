-- n_vmon_00h.lua
-- Trade talk of the first Veemon (copy 0) on the middle difficulty (h = hard), started by hit_n_vmon.lua when a
-- player addresses him. He looks for key item 11 (the Strange Figurine), then an armor and seven weapons, and offers
-- a fixed weapon or armor for the first one player 1 has. If the player accepts, itemchange59.lua carries out the
-- trade; without a fitting item he only talks.

-- g_SItem... is what he wants, g_TItem... what he gives: DB the table, ID the row in it. 0 means nothing found yet.
-- itemchange59.lua reads them.
g_SItemDB = 0
funcOpenMessage("talk", "n_vmon", "ブイモン")
if be:SYSctlFlagFolder("IS", 11) == 1 then
    -- Has key item 11, the Strange Figurine: offers weapon 85, Denji Prince alpha.
    mswk61340 = "TALKFONT02/font00/I<400>"
    funcOneMessage(mswk61340)
    mswk61341 = "TALKFONT02/font00/I<401>"
    funcOneMessage(mswk61341)
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 85
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 24, 0, 0) == 1 then
    -- Armor2 24, Beast Board alpha, for armor1 12, Astral Core alpha. In these trades armor1 holds the Cores, armor2
    -- the Boards.
    mswk61342 = "TALKFONT02/font00/I<402>"
    funcOneMessage(mswk61342)
    mswk61343 = "TALKFONT02/font00/I<403>"
    funcOneMessage(mswk61343)
    g_SItemDB = "armor2"
    g_SItemID = 24
    g_TItemDB = "armor1"
    g_TItemID = 12
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 60, 0, 0) == 1 then
    -- Weapon 60, Rune Blade alpha, for weapon 151, Dbl Rapier beta.
    mswk61344 = "TALKFONT02/font00/I<404>"
    funcOneMessage(mswk61344)
    mswk61345 = "TALKFONT02/font00/I<405>"
    funcOneMessage(mswk61345)
    g_SItemDB = "weapon"
    g_SItemID = 60
    g_TItemDB = "weapon"
    g_TItemID = 151
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 110, 0, 0) == 1 then
    -- Weapon 110, Hekatoncheir alpha, for weapon 51, Dyno Tooth beta.
    mswk61346 = "TALKFONT02/font00/I<406>"
    funcOneMessage(mswk61346)
    mswk61347 = "TALKFONT02/font00/I<407>"
    funcOneMessage(mswk61347)
    g_SItemDB = "weapon"
    g_SItemID = 110
    g_TItemDB = "weapon"
    g_TItemID = 51
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 135, 0, 0) == 1 then
    -- Weapon 135, Tri-edge alpha, for weapon 27, Long Sword gamma.
    mswk61348 = "TALKFONT02/font00/I<408>"
    funcOneMessage(mswk61348)
    mswk61349 = "TALKFONT02/font00/I<409>"
    funcOneMessage(mswk61349)
    g_SItemDB = "weapon"
    g_SItemID = 135
    g_TItemDB = "weapon"
    g_TItemID = 27
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 226, 0, 0) == 1 then
    -- Weapon 226, Grand Blade beta, for weapon 210, Blaster Gun alpha.
    mswk61350 = "TALKFONT02/font00/I<410>"
    funcOneMessage(mswk61350)
    mswk61351 = "TALKFONT02/font00/I<411>"
    funcOneMessage(mswk61351)
    g_SItemDB = "weapon"
    g_SItemID = 226
    g_TItemDB = "weapon"
    g_TItemID = 210
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 126, 0, 0) == 1 then
    -- Weapon 126, Bone Blade beta, for armor2 3, Atlas Board alpha.
    mswk61352 = "TALKFONT02/font00/I<412>"
    funcOneMessage(mswk61352)
    mswk61353 = "TALKFONT02/font00/I<413>"
    funcOneMessage(mswk61353)
    g_SItemDB = "weapon"
    g_SItemID = 126
    g_TItemDB = "armor2"
    g_TItemID = 3
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 101, 0, 0) == 1 then
    -- Weapon 101, Dbl Axe beta, for armor2 30, EXP Board alpha.
    mswk61354 = "TALKFONT02/font00/I<414>"
    funcOneMessage(mswk61354)
    mswk61355 = "TALKFONT02/font00/I<415>"
    funcOneMessage(mswk61355)
    g_SItemDB = "weapon"
    g_SItemID = 101
    g_TItemDB = "armor2"
    g_TItemID = 30
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 166, 0, 0) == 1 then
    -- Weapon 166, Flame Rose beta, for weapon 153, Dbl Rapier delta.
    mswk61356 = "TALKFONT02/font00/I<416>"
    funcOneMessage(mswk61356)
    mswk61357 = "TALKFONT02/font00/I<417>"
    funcOneMessage(mswk61357)
    g_SItemDB = "weapon"
    g_SItemID = 166
    g_TItemDB = "weapon"
    g_TItemID = 153
else
    -- Player 1 has nothing he wants: he asks him to come back with other items and the talk is over.
    mswk61358 = "TALKFONT02/font00/I<418>"
    funcOneMessage(mswk61358)
    mswk61359 = "TALKFONT02/font00/I<419>"
    funcOneMessage(mswk61359)
    funcCloseMessage("talk", "n_vmon", "ブイモン")
end
-- Something was found: the player is offered two answers.
if g_SItemDB ~= 0 then
    mswk61360 = "TALKFONT02/font01/I<71>"
    mswk61361 = "TALKFONT02/font02/I<72>"
    mswk61362 = "TALKFONT02/font00/I<420>"
    mswk61363 = "TALKFONT02/font00/I<421>"
    funcChoiceMessage(mswk61360, mswk61361)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- First answer, accepted: itemchange59.lua takes the wanted item, gives the offered one and sets flag 388 (the
    -- middle of the quest Trader Hall).
    be:DMcase(0)
    funcOneMessage(mswk61362)
    be:DMsetLua("itemchange59.lua")
    -- Second answer, refused: he grumbles, the window closes and nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61363)
    funcCloseMessage("talk", "n_vmon", "ブイモン")
    be:DMswtEnd()
end
be:DMrun()

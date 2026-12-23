-- n_prmame_00h.lua
-- Trade talk of the first PrinceMamemon (copy 0) on the middle difficulty, started by hit_n_prmame.lua when a player
-- addresses him. He looks for eight weapons and one armor and offers a fixed weapon or armor for the first one player
-- 1 has. If the player accepts, itemchange116.lua carries out the trade; with nothing to trade he only talks.

-- g_SItem... is what he wants, g_TItem... what he gives: DB the table, ID the row in it. 0 means nothing found yet.
-- itemchange116.lua reads them.
g_SItemDB = 0
funcOpenMessage("talk", "n_prmame", "プリンスマメモン")
if be:SYSctlDeviceFolder("IS", 0, "weapon", 60, 0, 0) == 1 then
    -- Has weapon 60, Rune Blade alpha: offers weapon 160, Apocalypse alpha.
    mswk61421 = "TALKFONT02/font00/I<347>"
    funcOneMessage(mswk61421)
    mswk61422 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61422)
    mswk61423 = "TALKFONT02/font00/I<349>"
    funcOneMessage(mswk61423)
    g_SItemDB = "weapon"
    g_SItemID = 60
    g_TItemDB = "weapon"
    g_TItemID = 160
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 110, 0, 0) == 1 then
    -- Weapon 110, Hekatoncheir alpha, for weapon 101, Dbl Axe beta.
    mswk61424 = "TALKFONT02/font00/I<350>"
    funcOneMessage(mswk61424)
    mswk61425 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61425)
    mswk61426 = "TALKFONT02/font00/I<351>"
    funcOneMessage(mswk61426)
    g_SItemDB = "weapon"
    g_SItemID = 110
    g_TItemDB = "weapon"
    g_TItemID = 101
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 135, 0, 0) == 1 then
    -- Weapon 135, Tri-edge alpha, for weapon 2, Battle Hawk gamma.
    mswk61427 = "TALKFONT02/font00/I<352>"
    funcOneMessage(mswk61427)
    mswk61428 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61428)
    mswk61429 = "TALKFONT02/font00/I<353>"
    funcOneMessage(mswk61429)
    g_SItemDB = "weapon"
    g_SItemID = 135
    g_TItemDB = "weapon"
    g_TItemID = 2
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 201, 0, 0) == 1 then
    -- Weapon 201, Beam Magnum beta, for weapon 185, D Slayer alpha.
    mswk61430 = "TALKFONT02/font00/I<354>"
    funcOneMessage(mswk61430)
    mswk61431 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61431)
    mswk61432 = "TALKFONT02/font00/I<355>"
    funcOneMessage(mswk61432)
    g_SItemDB = "weapon"
    g_SItemID = 201
    g_TItemDB = "weapon"
    g_TItemID = 185
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 235, 0, 0) == 1 then
    -- Weapon 235, Sword Break alpha, for armor2 12, Ice Board alpha.
    mswk61433 = "TALKFONT02/font00/I<356>"
    funcOneMessage(mswk61433)
    mswk61434 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61434)
    mswk61435 = "TALKFONT02/font00/I<357>"
    funcOneMessage(mswk61435)
    g_SItemDB = "weapon"
    g_SItemID = 235
    g_TItemDB = "armor2"
    g_TItemID = 12
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 26, 0, 0) == 1 then
    -- Weapon 26, Long Sword beta, for weapon 53, Dyno Tooth delta.
    mswk61436 = "TALKFONT02/font00/I<358>"
    funcOneMessage(mswk61436)
    mswk61437 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61437)
    mswk61438 = "TALKFONT02/font00/I<359>"
    funcOneMessage(mswk61438)
    g_SItemDB = "weapon"
    g_SItemID = 26
    g_TItemDB = "weapon"
    g_TItemID = 53
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 3, 0, 0) == 1 then
    -- Armor1 3, Aegis Core alpha, for weapon 70, Dragoon alpha.
    mswk61439 = "TALKFONT02/font00/I<360>"
    funcOneMessage(mswk61439)
    mswk61440 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61440)
    mswk61441 = "TALKFONT02/font00/I<361>"
    funcOneMessage(mswk61441)
    g_SItemDB = "armor1"
    g_SItemID = 3
    g_TItemDB = "weapon"
    g_TItemID = 70
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 20, 0, 0) == 1 then
    -- Weapon 20, Soul Burn alpha, for weapon 120, Meteor Force alpha.
    mswk61442 = "TALKFONT02/font00/I<362>"
    funcOneMessage(mswk61442)
    mswk61443 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61443)
    mswk61444 = "TALKFONT02/font00/I<363>"
    funcOneMessage(mswk61444)
    g_SItemDB = "weapon"
    g_SItemID = 20
    g_TItemDB = "weapon"
    g_TItemID = 120
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 70, 0, 0) == 1 then
    -- Weapon 70, Dragoon alpha, for weapon 170, Photon Edge alpha.
    mswk61445 = "TALKFONT02/font00/I<364>"
    funcOneMessage(mswk61445)
    mswk61446 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61446)
    mswk61447 = "TALKFONT02/font00/I<365>"
    funcOneMessage(mswk61447)
    g_SItemDB = "weapon"
    g_SItemID = 70
    g_TItemDB = "weapon"
    g_TItemID = 170
else
    -- Player 1 has nothing he wants: two pages and the talk is over.
    mswk61448 = "TALKFONT02/font00/I<366>"
    funcOneMessage(mswk61448)
    mswk61449 = "TALKFONT02/font00/I<367>"
    funcOneMessage(mswk61449)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
end
-- Something was found: the player is offered two answers.
if g_SItemDB ~= 0 then
    mswk61450 = "TALKFONT02/font01/I<71>"
    mswk61451 = "TALKFONT02/font02/I<72>"
    mswk61452 = "TALKFONT02/font00/I<368>"
    mswk61453 = "TALKFONT02/font00/I<369>"
    funcChoiceMessage(mswk61450, mswk61451)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- First answer, accepted: a page of thanks, then itemchange116.lua takes the wanted item from player 1 and gives
    -- the offered one.
    be:DMcase(0)
    funcOneMessage(mswk61452)
    be:DMsetLua("itemchange116.lua")
    -- Second answer, refused: he is disappointed, the window closes and nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61453)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
    be:DMswtEnd()
end
be:DMrun()

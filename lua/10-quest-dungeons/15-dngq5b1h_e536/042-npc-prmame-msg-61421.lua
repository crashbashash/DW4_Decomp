-- n_prmame_00h.lua
-- Trade talk of the first PrinceMamemon (copy 0) on hard difficulty, started by hit_n_prmame.lua when a player speaks
-- to him. He offers a fixed weapon or board for the first of eight weapons and one core that player 1 carries. If the
-- player accepts, itemchange116.lua carries out the trade; with nothing to trade he only complains that nobody has
-- what he wants.

-- 0 means nothing to trade was found. Below, g_SItemDB and g_SItemID are the table and row of the item he wants,
-- g_TItemDB and g_TItemID of the one he gives.
g_SItemDB = 0
funcOpenMessage("talk", "n_prmame", "プリンスマメモン")
-- Only player 1's folder is searched, and only the first match counts. Wants Rune Blade alpha, gives Apocalypse
-- alpha.
if be:SYSctlDeviceFolder("IS", 0, "weapon", 60, 0, 0) == 1 then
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
-- Wants Hekatoncheir alpha, gives Dbl Axe beta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 110, 0, 0) == 1 then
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
-- Wants Tri-edge alpha, gives Battle Hawk gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 135, 0, 0) == 1 then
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
-- Wants Beam Magnum beta, gives D Slayer alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 201, 0, 0) == 1 then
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
-- Wants Sword Break alpha, gives Ice Board alpha (armor2 holds the boards).
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 235, 0, 0) == 1 then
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
-- Wants Long Sword beta, gives Dyno Tooth delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 26, 0, 0) == 1 then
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
-- Wants Aegis Core alpha (armor1 holds the cores), gives Dragoon alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 3, 0, 0) == 1 then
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
-- Wants Soul Burn alpha, gives Meteor Force alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 20, 0, 0) == 1 then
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
-- Wants Dragoon alpha, gives Photon Edge alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 70, 0, 0) == 1 then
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
-- Player 1 has none of the nine: two pages without an offer.
else
    mswk61448 = "TALKFONT02/font00/I<366>"
    funcOneMessage(mswk61448)
    mswk61449 = "TALKFONT02/font00/I<367>"
    funcOneMessage(mswk61449)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
end
-- Something was found: the player may accept or refuse the trade.
if g_SItemDB ~= 0 then
    mswk61450 = "TALKFONT02/font01/I<71>"
    mswk61451 = "TALKFONT02/font02/I<72>"
    mswk61452 = "TALKFONT02/font00/I<368>"
    mswk61453 = "TALKFONT02/font00/I<369>"
    funcChoiceMessage(mswk61450, mswk61451)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: he is pleased, then itemchange116.lua takes the wanted item, gives the offered one and sets flag 388
    -- (the middle of the quest Trader Hall).
    be:DMcase(0)
    funcOneMessage(mswk61452)
    be:DMsetLua("itemchange116.lua")
    -- Refused: he is disappointed and the talk ends; nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61453)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
    be:DMswtEnd()
end
be:DMrun()

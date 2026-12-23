-- n_prmame_00h.lua
-- Trade talk of the first PrinceMamemon (copy 0) on hard difficulty, started when a player hits him. He looks for
-- eight weapons and one core (armor1) and offers a fixed weapon or, once, a board (armor2) for the first one found.
-- If the player accepts, itemchange116.lua swaps them; with nothing to trade he only talks.
g_SItemDB = 0
funcOpenMessage("talk", "n_prmame", "プリンスマメモン")
-- Wants the Rune Blade alpha, gives the Apocalypse alpha. The 0 after IS is player 1: only his folder is searched.
if be:SYSctlDeviceFolder("IS", 0, "weapon", 60, 0, 0) == 1 then
    mswk61421 = "TALKFONT02/font00/I<347>"
    funcOneMessage(mswk61421)
    mswk61422 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61422)
    mswk61423 = "TALKFONT02/font00/I<349>"
    funcOneMessage(mswk61423)
    -- g_SItem... is what the player gives away, g_TItem... what he gets: DB is the table, ID the row in it.
    -- itemchange116.lua reads them.
    g_SItemDB = "weapon"
    g_SItemID = 60
    g_TItemDB = "weapon"
    g_TItemID = 160
-- Wants the Hekatoncheir alpha, gives the Dbl Axe beta.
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
-- Wants the Tri-edge alpha, gives the Battle Hawk gamma.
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
-- Wants the Beam Magnum beta, gives the D Slayer alpha.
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
-- Wants the Sword Break alpha, gives the Ice Board alpha, the only armour he offers.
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
-- Wants the Long Sword beta, gives the Dyno Tooth delta.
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
-- Wants the Aegis Core alpha, gives the Dragoon alpha.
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
-- Wants the Soul Burn alpha, gives the Meteor Force alpha.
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
-- Wants the Dragoon alpha, which he himself gives for the Aegis Core; gives the Photon Edge alpha.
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
-- Nothing he wants was found: two pages of talk, then the window closes.
else
    mswk61448 = "TALKFONT02/font00/I<366>"
    funcOneMessage(mswk61448)
    mswk61449 = "TALKFONT02/font00/I<367>"
    funcOneMessage(mswk61449)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
end
-- g_SItemDB is still the 0 from the top when nothing was found; otherwise the player is asked whether to trade.
if g_SItemDB ~= 0 then
    mswk61450 = "TALKFONT02/font01/I<71>"
    mswk61451 = "TALKFONT02/font02/I<72>"
    mswk61452 = "TALKFONT02/font00/I<368>"
    mswk61453 = "TALKFONT02/font00/I<369>"
    funcChoiceMessage(mswk61450, mswk61451)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- First line, he accepts: itemchange116.lua takes the one item, gives the other and sets flag 388 (the middle of
    -- the quest Trader Hall).
    be:DMcase(0)
    funcOneMessage(mswk61452)
    be:DMsetLua("itemchange116.lua")
    -- Second line, he declines: one more page, and nothing is swapped.
    be:DMcase(1)
    funcOneMessage(mswk61453)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
    be:DMswtEnd()
end
be:DMrun()

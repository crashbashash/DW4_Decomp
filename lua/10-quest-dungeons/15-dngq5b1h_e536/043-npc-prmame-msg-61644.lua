-- n_prmame_00v.lua
-- Trade talk of the first PrinceMamemon (copy 0) on very hard difficulty, started by hit_n_prmame.lua when a player
-- speaks to him. He offers a fixed weapon or core for the first of nine weapons that player 1 carries. If the player
-- accepts, itemchange116.lua carries out the trade; with nothing to trade he only complains that nobody has what he
-- wants.

-- 0 means nothing to trade was found. Below, g_SItemDB and g_SItemID are the table and row of the item he wants,
-- g_TItemDB and g_TItemID of the one he gives.
g_SItemDB = 0
funcOpenMessage("talk", "n_prmame", "プリンスマメモン")
-- Only player 1's folder is searched, and only the first match counts. Wants Mighty Talon alpha, gives Kamikiri Maru
-- gamma.
if be:SYSctlDeviceFolder("IS", 0, "weapon", 175, 0, 0) == 1 then
    mswk61644 = "TALKFONT02/font00/I<370>"
    funcOneMessage(mswk61644)
    mswk61645 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61645)
    mswk61646 = "TALKFONT02/font00/I<371>"
    funcOneMessage(mswk61646)
    g_SItemDB = "weapon"
    g_SItemID = 175
    g_TItemDB = "weapon"
    g_TItemID = 77
-- Wants Kamikiri Maru alpha, gives Sword Break alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 75, 0, 0) == 1 then
    mswk61647 = "TALKFONT02/font00/I<372>"
    funcOneMessage(mswk61647)
    mswk61648 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61648)
    mswk61649 = "TALKFONT02/font00/I<373>"
    funcOneMessage(mswk61649)
    g_SItemDB = "weapon"
    g_SItemID = 75
    g_TItemDB = "weapon"
    g_TItemID = 235
-- Wants Beam Magnum alpha, gives Dbl Rapier gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 200, 0, 0) == 1 then
    mswk61650 = "TALKFONT02/font00/I<374>"
    funcOneMessage(mswk61650)
    mswk61651 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61651)
    mswk61652 = "TALKFONT02/font00/I<375>"
    funcOneMessage(mswk61652)
    g_SItemDB = "weapon"
    g_SItemID = 200
    g_TItemDB = "weapon"
    g_TItemID = 152
-- Wants Crusher alpha, gives War Sword epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 10, 0, 0) == 1 then
    mswk61653 = "TALKFONT02/font00/I<376>"
    funcOneMessage(mswk61653)
    mswk61654 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61654)
    mswk61655 = "TALKFONT02/font00/I<377>"
    funcOneMessage(mswk61655)
    g_SItemDB = "weapon"
    g_SItemID = 10
    g_TItemDB = "weapon"
    g_TItemID = 34
-- Wants Victor Sword alpha, gives Cipher Core beta (armor1 holds the cores).
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 35, 0, 0) == 1 then
    mswk61656 = "TALKFONT02/font00/I<378>"
    funcOneMessage(mswk61656)
    mswk61657 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61657)
    mswk61658 = "TALKFONT02/font00/I<379>"
    funcOneMessage(mswk61658)
    g_SItemDB = "weapon"
    g_SItemID = 35
    g_TItemDB = "armor1"
    g_TItemID = 10
-- Wants Battle Hawk gamma, gives Vulture Core alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 2, 0, 0) == 1 then
    mswk61659 = "TALKFONT02/font00/I<380>"
    funcOneMessage(mswk61659)
    mswk61660 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61660)
    mswk61661 = "TALKFONT02/font00/I<381>"
    funcOneMessage(mswk61661)
    g_SItemDB = "weapon"
    g_SItemID = 2
    g_TItemDB = "armor1"
    g_TItemID = 6
-- Wants Battle Hawk delta, gives War Sword epsilon too.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 3, 0, 0) == 1 then
    mswk61662 = "TALKFONT02/font00/I<382>"
    funcOneMessage(mswk61662)
    mswk61663 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61663)
    mswk61664 = "TALKFONT02/font00/I<377>"
    funcOneMessage(mswk61664)
    g_SItemDB = "weapon"
    g_SItemID = 3
    g_TItemDB = "weapon"
    g_TItemID = 34
-- Wants Kamikiri Maru delta, gives Long Sword epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 78, 0, 0) == 1 then
    mswk61665 = "TALKFONT02/font00/I<383>"
    funcOneMessage(mswk61665)
    mswk61666 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61666)
    mswk61667 = "TALKFONT02/font00/I<384>"
    funcOneMessage(mswk61667)
    g_SItemDB = "weapon"
    g_SItemID = 78
    g_TItemDB = "weapon"
    g_TItemID = 29
-- Wants Grand Blade delta, gives Omega Raptor epsilon (called Death Raptor in the talk).
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 228, 0, 0) == 1 then
    mswk61668 = "TALKFONT02/font00/I<385>"
    funcOneMessage(mswk61668)
    mswk61669 = "TALKFONT02/font00/I<348>"
    funcOneMessage(mswk61669)
    mswk61670 = "TALKFONT02/font00/I<386>"
    funcOneMessage(mswk61670)
    g_SItemDB = "weapon"
    g_SItemID = 228
    g_TItemDB = "weapon"
    g_TItemID = 224
-- Player 1 has none of the nine: two pages without an offer.
else
    mswk61671 = "TALKFONT02/font00/I<366>"
    funcOneMessage(mswk61671)
    mswk61672 = "TALKFONT02/font00/I<367>"
    funcOneMessage(mswk61672)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
end
-- Something was found: the player may accept or refuse the trade.
if g_SItemDB ~= 0 then
    mswk61673 = "TALKFONT02/font01/I<71>"
    mswk61674 = "TALKFONT02/font02/I<72>"
    mswk61675 = "TALKFONT02/font00/I<368>"
    mswk61676 = "TALKFONT02/font00/I<369>"
    funcChoiceMessage(mswk61673, mswk61674)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: he is pleased, then itemchange116.lua takes the wanted item, gives the offered one and sets flag 388
    -- (the middle of the quest Trader Hall).
    be:DMcase(0)
    funcOneMessage(mswk61675)
    be:DMsetLua("itemchange116.lua")
    -- Refused: he is disappointed and the talk ends; nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61676)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
    be:DMswtEnd()
end
be:DMrun()

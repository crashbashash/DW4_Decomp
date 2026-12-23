-- n_weregaru_00v.lua
-- Trade talk of WereGarurumon on very hard difficulty (v), started by hit_n_weregaru.lua when a player hits, that is
-- addresses, him. He offers another weapon or an armor for the first of nine weapons on his list that player 1 has.
-- If the player accepts, itemchange135.lua swaps them; without a fitting weapon he only talks.

-- g_SItem... is what he wants from the player, g_TItem... what he gives; itemchange135.lua reads both. 0 means
-- nothing suitable has been found yet.
g_SItemDB = 0
funcOpenMessage("talk", "n_weregaru", "ワーガルルモン")
-- The equipment of player 1 (number 0) is searched; the first find counts. He does not ask for key item 11. Long
-- Sword alpha for Bone Blade gamma.
if be:SYSctlDeviceFolder("IS", 0, "weapon", 25, 0, 0) == 1 then
    mswk61677 = "TALKFONT02/font00/I<479>"
    funcOneMessage(mswk61677)
    mswk61678 = "TALKFONT02/font00/I<480>"
    funcOneMessage(mswk61678)
    g_SItemDB = "weapon"
    g_SItemID = 25
    g_TItemDB = "weapon"
    g_TItemID = 127
-- Dyno Tooth alpha for Sword Break alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 50, 0, 0) == 1 then
    mswk61679 = "TALKFONT02/font00/I<481>"
    funcOneMessage(mswk61679)
    mswk61680 = "TALKFONT02/font00/I<458>"
    funcOneMessage(mswk61680)
    g_SItemDB = "weapon"
    g_SItemID = 50
    g_TItemDB = "weapon"
    g_TItemID = 235
-- Beam Magnum alpha for Battle Hawk delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 200, 0, 0) == 1 then
    mswk61681 = "TALKFONT02/font00/I<482>"
    funcOneMessage(mswk61681)
    mswk61682 = "TALKFONT02/font00/I<483>"
    funcOneMessage(mswk61682)
    g_SItemDB = "weapon"
    g_SItemID = 200
    g_TItemDB = "weapon"
    g_TItemID = 3
-- Tri-edge alpha for War Sword epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 135, 0, 0) == 1 then
    mswk61683 = "TALKFONT02/font00/I<484>"
    funcOneMessage(mswk61683)
    mswk61684 = "TALKFONT02/font00/I<485>"
    funcOneMessage(mswk61684)
    g_SItemDB = "weapon"
    g_SItemID = 135
    g_TItemDB = "weapon"
    g_TItemID = 34
-- Beam Magnum gamma for the armor Wizard Core alpha. armor1 are the Cores, armor2 the Boards.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 202, 0, 0) == 1 then
    mswk61685 = "TALKFONT02/font00/I<486>"
    funcOneMessage(mswk61685)
    mswk61686 = "TALKFONT02/font00/I<487>"
    funcOneMessage(mswk61686)
    g_SItemDB = "weapon"
    g_SItemID = 202
    g_TItemDB = "armor1"
    g_TItemID = 15
-- Long Sword gamma, also for War Sword epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 27, 0, 0) == 1 then
    mswk61687 = "TALKFONT02/font00/I<488>"
    funcOneMessage(mswk61687)
    mswk61688 = "TALKFONT02/font00/I<485>"
    funcOneMessage(mswk61688)
    g_SItemDB = "weapon"
    g_SItemID = 27
    g_TItemDB = "weapon"
    g_TItemID = 34
-- Dbl Rapier gamma for the armor Divine Core alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 152, 0, 0) == 1 then
    mswk61689 = "TALKFONT02/font00/I<489>"
    funcOneMessage(mswk61689)
    mswk61690 = "TALKFONT02/font00/I<490>"
    funcOneMessage(mswk61690)
    g_SItemDB = "weapon"
    g_SItemID = 152
    g_TItemDB = "armor1"
    g_TItemID = 24
-- Beam Magnum delta for Long Sword epsilon, which he takes back in the next trade.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 203, 0, 0) == 1 then
    mswk61691 = "TALKFONT02/font00/I<491>"
    funcOneMessage(mswk61691)
    mswk61692 = "TALKFONT02/font00/I<492>"
    funcOneMessage(mswk61692)
    g_SItemDB = "weapon"
    g_SItemID = 203
    g_TItemDB = "weapon"
    g_TItemID = 29
-- Long Sword epsilon for the armor Rack Board gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 29, 0, 0) == 1 then
    mswk61693 = "TALKFONT02/font00/I<493>"
    funcOneMessage(mswk61693)
    mswk61694 = "TALKFONT02/font00/I<494>"
    funcOneMessage(mswk61694)
    g_SItemDB = "weapon"
    g_SItemID = 29
    g_TItemDB = "armor2"
    g_TItemID = 29
-- Nothing he wants: he claims to have finished trading and sends the player to the others. No flag is asked, so he
-- says so even before any trade.
else
    mswk61695 = "TALKFONT02/font00/I<475>"
    funcOneMessage(mswk61695)
    mswk61696 = "TALKFONT02/font00/I<476>"
    funcOneMessage(mswk61696)
    funcCloseMessage("talk", "n_weregaru", "ワーガルルモン")
end
-- Something was found: the player chooses whether to trade.
if g_SItemDB ~= 0 then
    mswk61697 = "TALKFONT02/font01/I<71>"
    mswk61698 = "TALKFONT02/font02/I<72>"
    mswk61699 = "TALKFONT02/font00/I<477>"
    mswk61700 = "TALKFONT02/font00/I<478>"
    funcChoiceMessage(mswk61697, mswk61698)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    be:DMcase(0)
    funcOneMessage(mswk61699)
    -- First choice, accepted: this script swaps the items and sets flag 388 (the middle of the quest Trader Hall).
    be:DMsetLua("itemchange135.lua")
    -- Second choice, declined: he complains, and nothing is swapped.
    be:DMcase(1)
    funcOneMessage(mswk61700)
    funcCloseMessage("talk", "n_weregaru", "ワーガルルモン")
    be:DMswtEnd()
end
be:DMrun()

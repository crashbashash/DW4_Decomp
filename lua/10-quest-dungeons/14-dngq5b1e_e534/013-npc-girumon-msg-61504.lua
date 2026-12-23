-- n_girumon_00v.lua
-- Trade talk of the first Guilmon (copy 0) on the highest difficulty, started when a player hits him. He looks for
-- key item 11 (the Strange Figurine), then eight weapons and one armor in player 1's folder, and offers a fixed
-- weapon for the first one found. If the player accepts, itemchange21.lua swaps the items; with nothing to trade he
-- only talks.

-- Stays 0 when he finds nothing he wants; then no choice is offered at the end.
g_SItemDB = 0
funcOpenMessage("talk", "n_girumon", "ギルモン")
-- Key item 11 is the Strange Figurine, an offering kept among the party's key items. It is asked for first, before
-- any equipment.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61504 = "TALKFONT02/font00/I<234>"
    funcOneMessage(mswk61504)
    mswk61505 = "TALKFONT02/font00/I<257>"
    funcOneMessage(mswk61505)
    -- The four globals tell the exchange script what to take (g_SItem...) and what to give (g_TItem...): the table
    -- and the row in it.
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 0
-- Player 1's folder (0) is searched. Weapon 25 is Long Sword alpha; he gives 235, Sword Break alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 25, 0, 0) == 1 then
    mswk61506 = "TALKFONT02/font00/I<276>"
    funcOneMessage(mswk61506)
    mswk61507 = "TALKFONT02/font00/I<277>"
    funcOneMessage(mswk61507)
    g_SItemDB = "weapon"
    g_SItemID = 25
    g_TItemDB = "weapon"
    g_TItemID = 235
-- Weapon 50, Dyno Tooth alpha, for 60, Rune Blade alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 50, 0, 0) == 1 then
    mswk61508 = "TALKFONT02/font00/I<278>"
    funcOneMessage(mswk61508)
    mswk61509 = "TALKFONT02/font00/I<279>"
    funcOneMessage(mswk61509)
    g_SItemDB = "weapon"
    g_SItemID = 50
    g_TItemDB = "weapon"
    g_TItemID = 60
-- Weapon 75 for 10, Crusher alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 75, 0, 0) == 1 then
    mswk61510 = "TALKFONT02/font00/I<268>"
    funcOneMessage(mswk61510)
    mswk61511 = "TALKFONT02/font00/I<280>"
    funcOneMessage(mswk61511)
    g_SItemDB = "weapon"
    g_SItemID = 75
    g_TItemDB = "weapon"
    g_TItemID = 10
-- Weapon 160, Apocalypse alpha, for 78, Kamikiri Maru delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 160, 0, 0) == 1 then
    mswk61512 = "TALKFONT02/font00/I<281>"
    funcOneMessage(mswk61512)
    mswk61513 = "TALKFONT02/font00/I<282>"
    funcOneMessage(mswk61513)
    g_SItemDB = "weapon"
    g_SItemID = 160
    g_TItemDB = "weapon"
    g_TItemID = 78
-- The only armor on his list: armor1 10, Cipher Core beta, for weapon 199, Drill Bunker epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 10, 0, 0) == 1 then
    mswk61514 = "TALKFONT02/font00/I<283>"
    funcOneMessage(mswk61514)
    mswk61515 = "TALKFONT02/font00/I<284>"
    funcOneMessage(mswk61515)
    g_SItemDB = "armor1"
    g_SItemID = 10
    g_TItemDB = "weapon"
    g_TItemID = 199
-- Weapon 177 for 34, War Sword epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 177, 0, 0) == 1 then
    mswk61516 = "TALKFONT02/font00/I<272>"
    funcOneMessage(mswk61516)
    mswk61517 = "TALKFONT02/font00/I<285>"
    funcOneMessage(mswk61517)
    g_SItemDB = "weapon"
    g_SItemID = 177
    g_TItemDB = "weapon"
    g_TItemID = 34
-- Weapon 2, Battle Hawk gamma, also for 34, War Sword epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 2, 0, 0) == 1 then
    mswk61518 = "TALKFONT02/font00/I<286>"
    funcOneMessage(mswk61518)
    mswk61519 = "TALKFONT02/font00/I<285>"
    funcOneMessage(mswk61519)
    g_SItemDB = "weapon"
    g_SItemID = 2
    g_TItemDB = "weapon"
    g_TItemID = 34
-- Weapon 127, Bone Blade gamma, for 103, Dbl Axe delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 127, 0, 0) == 1 then
    mswk61520 = "TALKFONT02/font00/I<287>"
    funcOneMessage(mswk61520)
    mswk61521 = "TALKFONT02/font00/I<288>"
    funcOneMessage(mswk61521)
    g_SItemDB = "weapon"
    g_SItemID = 127
    g_TItemDB = "weapon"
    g_TItemID = 103
-- Weapon 153, Dbl Rapier delta, for 29, Long Sword epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 153, 0, 0) == 1 then
    mswk61522 = "TALKFONT02/font00/I<289>"
    funcOneMessage(mswk61522)
    mswk61523 = "TALKFONT02/font00/I<290>"
    funcOneMessage(mswk61523)
    g_SItemDB = "weapon"
    g_SItemID = 153
    g_TItemDB = "weapon"
    g_TItemID = 29
-- Nothing he wants: two pages of talk, and the window closes.
else
    mswk61524 = "TALKFONT02/font00/I<252>"
    funcOneMessage(mswk61524)
    mswk61525 = "TALKFONT02/font00/I<253>"
    funcOneMessage(mswk61525)
    funcCloseMessage("talk", "n_girumon", "ギルモン")
end
-- Something was found: the player chooses whether to trade.
if g_SItemDB ~= 0 then
    mswk61526 = "TALKFONT02/font01/I<71>"
    mswk61527 = "TALKFONT02/font02/I<72>"
    mswk61528 = "TALKFONT02/font00/I<254>"
    mswk61529 = "TALKFONT02/font00/I<255>"
    funcChoiceMessage(mswk61526, mswk61527)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    be:DMcase(0)
    funcOneMessage(mswk61528)
    -- Accepted: this script takes the item, gives the new one and sets flag 388 (the middle of the quest Trader
    -- Hall).
    be:DMsetLua("itemchange21.lua")
    -- Declined: he answers and the window closes, nothing is swapped.
    be:DMcase(1)
    funcOneMessage(mswk61529)
    funcCloseMessage("talk", "n_girumon", "ギルモン")
    be:DMswtEnd()
end
be:DMrun()

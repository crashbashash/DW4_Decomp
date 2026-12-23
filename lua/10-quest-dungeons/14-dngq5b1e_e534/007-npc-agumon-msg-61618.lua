-- n_agumon_01v.lua
-- Trade talk of the second Agumon (copy 1) on very hard difficulty, started when a player hits him. He looks for the
-- Strange Figurine (key item 11), then eight weapons and one armour, and offers a fixed weapon or armour for the
-- first one found. If the player accepts, itemchange97.lua swaps the items and sets flag 388 (the middle of the quest
-- Trader Hall); with nothing to trade he only talks.
g_SItemDB = 0
funcOpenMessage("talk", "n_agumon", "アグモン")
-- Key item 11 is the Strange Figurine, the offering among the party's key items. He gives Beam Magnum alpha for it.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61618 = "TALKFONT02/font00/I<109>"
    funcOneMessage(mswk61618)
    mswk61619 = "TALKFONT02/font00/I<149>"
    funcOneMessage(mswk61619)
    -- g_SItem... is what the player gives, g_TItem... what he gets: table and row. The item change script reads them.
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 200
-- Only player 1's folder is searched (the 0). Mighty Talon alpha for Battle Hawk gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 175, 0, 0) == 1 then
    mswk61620 = "TALKFONT02/font00/I<150>"
    funcOneMessage(mswk61620)
    mswk61621 = "TALKFONT02/font00/I<151>"
    funcOneMessage(mswk61621)
    g_SItemDB = "weapon"
    g_SItemID = 175
    g_TItemDB = "weapon"
    g_TItemID = 2
-- Battle Hawk alpha for Long Sword gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 0, 0, 0) == 1 then
    mswk61622 = "TALKFONT02/font00/I<152>"
    funcOneMessage(mswk61622)
    mswk61623 = "TALKFONT02/font00/I<153>"
    funcOneMessage(mswk61623)
    g_SItemDB = "weapon"
    g_SItemID = 0
    g_TItemDB = "weapon"
    g_TItemID = 27
-- Kamikiri Maru alpha for Sword Break alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 75, 0, 0) == 1 then
    mswk61624 = "TALKFONT02/font00/I<154>"
    funcOneMessage(mswk61624)
    mswk61625 = "TALKFONT02/font00/I<155>"
    funcOneMessage(mswk61625)
    g_SItemDB = "weapon"
    g_SItemID = 75
    g_TItemDB = "weapon"
    g_TItemID = 235
-- Apocalypse alpha for War Sword epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 160, 0, 0) == 1 then
    mswk61626 = "TALKFONT02/font00/I<156>"
    funcOneMessage(mswk61626)
    mswk61627 = "TALKFONT02/font00/I<157>"
    funcOneMessage(mswk61627)
    g_SItemDB = "weapon"
    g_SItemID = 160
    g_TItemDB = "weapon"
    g_TItemID = 34
-- Mighty Talon gamma for Dyno Tooth gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 177, 0, 0) == 1 then
    mswk61628 = "TALKFONT02/font00/I<158>"
    funcOneMessage(mswk61628)
    mswk61629 = "TALKFONT02/font00/I<159>"
    funcOneMessage(mswk61629)
    g_SItemDB = "weapon"
    g_SItemID = 177
    g_TItemDB = "weapon"
    g_TItemID = 52
-- armor1 holds the cores (armor2 the boards). Divine Core alpha for Ankokuten epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 24, 0, 0) == 1 then
    mswk61630 = "TALKFONT02/font00/I<160>"
    funcOneMessage(mswk61630)
    mswk61631 = "TALKFONT02/font00/I<161>"
    funcOneMessage(mswk61631)
    g_SItemDB = "armor1"
    g_SItemID = 24
    g_TItemDB = "weapon"
    g_TItemID = 99
-- Dbl Axe gamma for Brave Core beta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 102, 0, 0) == 1 then
    mswk61632 = "TALKFONT02/font00/I<162>"
    funcOneMessage(mswk61632)
    mswk61633 = "TALKFONT02/font00/I<163>"
    funcOneMessage(mswk61633)
    g_SItemDB = "weapon"
    g_SItemID = 102
    g_TItemDB = "armor1"
    g_TItemID = 1
-- Bone Blade gamma for War Sword epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 127, 0, 0) == 1 then
    mswk61634 = "TALKFONT02/font00/I<164>"
    funcOneMessage(mswk61634)
    mswk61635 = "TALKFONT02/font00/I<157>"
    funcOneMessage(mswk61635)
    g_SItemDB = "weapon"
    g_SItemID = 127
    g_TItemDB = "weapon"
    g_TItemID = 34
-- Mighty Talon delta for Soul Burn epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 178, 0, 0) == 1 then
    mswk61636 = "TALKFONT02/font00/I<165>"
    funcOneMessage(mswk61636)
    mswk61637 = "TALKFONT02/font00/I<166>"
    funcOneMessage(mswk61637)
    g_SItemDB = "weapon"
    g_SItemID = 178
    g_TItemDB = "weapon"
    g_TItemID = 24
-- Nothing he wants: two pages of talk, and the window closes.
else
    mswk61638 = "TALKFONT02/font00/I<127>"
    funcOneMessage(mswk61638)
    mswk61639 = "TALKFONT02/font00/I<128>"
    funcOneMessage(mswk61639)
    funcCloseMessage("talk", "n_agumon", "アグモン")
end
-- Something was found (g_SItemDB is no longer 0): the player chooses whether to trade.
if g_SItemDB ~= 0 then
    mswk61640 = "TALKFONT02/font01/I<71>"
    mswk61641 = "TALKFONT02/font02/I<72>"
    mswk61642 = "TALKFONT02/font00/I<129>"
    mswk61643 = "TALKFONT02/font00/I<130>"
    funcChoiceMessage(mswk61640, mswk61641)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: itemchange97.lua takes the one item and gives the other.
    be:DMcase(0)
    funcOneMessage(mswk61642)
    be:DMsetLua("itemchange97.lua")
    -- Refused: a farewell, and nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61643)
    funcCloseMessage("talk", "n_agumon", "アグモン")
    be:DMswtEnd()
end
be:DMrun()

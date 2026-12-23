-- n_girumon_00h.lua
-- Trade talk of the first Guilmon (n_girumon, copy 0) on hard difficulty, started when a player hits him. He looks
-- for the Strange Figurine (key item 11), then seven weapons and one armour, and offers a fixed weapon or armour for
-- the first one found. If the player accepts, itemchange21.lua swaps the items and sets flag 388 (the middle of the
-- quest Trader Hall); with nothing to trade he only talks.
g_SItemDB = 0
funcOpenMessage("talk", "n_girumon", "ギルモン")
-- Key item 11 is the Strange Figurine, the offering among the party's key items. He gives Victor Sword alpha for it.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61292 = "TALKFONT02/font00/I<234>"
    funcOneMessage(mswk61292)
    mswk61293 = "TALKFONT02/font00/I<235>"
    funcOneMessage(mswk61293)
    -- g_SItem... is what the player gives, g_TItem... what he gets: table and row. The item change script reads them.
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 35
-- Only player 1's folder is searched (the 0). Crusher alpha for Mighty Talon alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 10, 0, 0) == 1 then
    mswk61294 = "TALKFONT02/font00/I<236>"
    funcOneMessage(mswk61294)
    mswk61295 = "TALKFONT02/font00/I<237>"
    funcOneMessage(mswk61295)
    g_SItemDB = "weapon"
    g_SItemID = 10
    g_TItemDB = "weapon"
    g_TItemID = 175
-- Rune Blade alpha for Grand Blade gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 60, 0, 0) == 1 then
    mswk61296 = "TALKFONT02/font00/I<238>"
    funcOneMessage(mswk61296)
    mswk61297 = "TALKFONT02/font00/I<239>"
    funcOneMessage(mswk61297)
    g_SItemDB = "weapon"
    g_SItemID = 60
    g_TItemDB = "weapon"
    g_TItemID = 227
-- Tri-edge alpha for Battle Hawk beta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 135, 0, 0) == 1 then
    mswk61298 = "TALKFONT02/font00/I<240>"
    funcOneMessage(mswk61298)
    mswk61299 = "TALKFONT02/font00/I<241>"
    funcOneMessage(mswk61299)
    g_SItemDB = "weapon"
    g_SItemID = 135
    g_TItemDB = "weapon"
    g_TItemID = 1
-- armor2 holds the boards, armor1 the cores. Fire Board alpha for Spirit Core alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 9, 0, 0) == 1 then
    mswk61300 = "TALKFONT02/font00/I<242>"
    funcOneMessage(mswk61300)
    mswk61301 = "TALKFONT02/font00/I<243>"
    funcOneMessage(mswk61301)
    g_SItemDB = "armor2"
    g_SItemID = 9
    g_TItemDB = "armor1"
    g_TItemID = 21
-- Mighty Talon beta for Armor Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 176, 0, 0) == 1 then
    mswk61302 = "TALKFONT02/font00/I<244>"
    funcOneMessage(mswk61302)
    mswk61303 = "TALKFONT02/font00/I<245>"
    funcOneMessage(mswk61303)
    g_SItemDB = "weapon"
    g_SItemID = 176
    g_TItemDB = "armor2"
    g_TItemID = 21
-- Dbl Rapier beta for Dark Crimson beta (weapon 141; the talk calls it Death Crimson beta).
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 151, 0, 0) == 1 then
    mswk61304 = "TALKFONT02/font00/I<246>"
    funcOneMessage(mswk61304)
    mswk61305 = "TALKFONT02/font00/I<247>"
    funcOneMessage(mswk61305)
    g_SItemDB = "weapon"
    g_SItemID = 151
    g_TItemDB = "weapon"
    g_TItemID = 141
-- Dyno Tooth beta for BIT Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 51, 0, 0) == 1 then
    mswk61306 = "TALKFONT02/font00/I<248>"
    funcOneMessage(mswk61306)
    mswk61307 = "TALKFONT02/font00/I<249>"
    funcOneMessage(mswk61307)
    g_SItemDB = "weapon"
    g_SItemID = 51
    g_TItemDB = "armor2"
    g_TItemID = 33
-- Long Sword delta for Dragoon alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 28, 0, 0) == 1 then
    mswk61308 = "TALKFONT02/font00/I<250>"
    funcOneMessage(mswk61308)
    mswk61309 = "TALKFONT02/font00/I<251>"
    funcOneMessage(mswk61309)
    g_SItemDB = "weapon"
    g_SItemID = 28
    g_TItemDB = "weapon"
    g_TItemID = 70
-- Nothing he wants: he asks the player to come back with other items, and the window closes.
else
    mswk61310 = "TALKFONT02/font00/I<252>"
    funcOneMessage(mswk61310)
    mswk61311 = "TALKFONT02/font00/I<253>"
    funcOneMessage(mswk61311)
    funcCloseMessage("talk", "n_girumon", "ギルモン")
end
-- Something was found (g_SItemDB is no longer 0): the player chooses whether to trade.
if g_SItemDB ~= 0 then
    mswk61312 = "TALKFONT02/font01/I<71>"
    mswk61313 = "TALKFONT02/font02/I<72>"
    mswk61314 = "TALKFONT02/font00/I<254>"
    mswk61315 = "TALKFONT02/font00/I<255>"
    funcChoiceMessage(mswk61312, mswk61313)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: he thanks, and itemchange21.lua takes the one item and gives the other.
    be:DMcase(0)
    funcOneMessage(mswk61314)
    be:DMsetLua("itemchange21.lua")
    -- Refused: he regrets it, and nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61315)
    funcCloseMessage("talk", "n_girumon", "ギルモン")
    be:DMswtEnd()
end
be:DMrun()

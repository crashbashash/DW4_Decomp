-- n_dorumon_00v.lua
-- Trade talk of the first Dorumon (copy 0) on very hard difficulty, started by hit_n_dorumon.lua. He offers a fixed
-- weapon or board for the first thing on his list that is found: the Strange Figurine (key item 11), then eight
-- weapons and a core of player 1. If the player accepts, itemchange40.lua makes the exchange; with nothing to trade
-- he only says so.

-- What he asks for (g_SItem...) and gives (g_TItem...): table and row, read later by the exchange script. 0 means no
-- trade was found.
g_SItemDB = 0
funcOpenMessage("talk", "n_dorumon", "ドルモン")
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61530 = "TALKFONT02/font00/I<178>"
    funcOneMessage(mswk61530)
    mswk61531 = "TALKFONT02/font00/I<219>"
    funcOneMessage(mswk61531)
    -- The Strange Figurine, a key item of the whole party, for a Long Sword alpha.
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 25
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 175, 0, 0) == 1 then
    mswk61532 = "TALKFONT02/font00/I<220>"
    funcOneMessage(mswk61532)
    mswk61533 = "TALKFONT02/font00/I<221>"
    funcOneMessage(mswk61533)
    -- Mighty Talon alpha for Victor Sword alpha.
    g_SItemDB = "weapon"
    g_SItemID = 175
    g_TItemDB = "weapon"
    g_TItemID = 35
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 50, 0, 0) == 1 then
    mswk61534 = "TALKFONT02/font00/I<214>"
    funcOneMessage(mswk61534)
    mswk61535 = "TALKFONT02/font00/I<222>"
    funcOneMessage(mswk61535)
    -- Dyno Tooth alpha for Sword Break alpha.
    g_SItemDB = "weapon"
    g_SItemID = 50
    g_TItemDB = "weapon"
    g_TItemID = 235
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 200, 0, 0) == 1 then
    mswk61536 = "TALKFONT02/font00/I<223>"
    funcOneMessage(mswk61536)
    mswk61537 = "TALKFONT02/font00/I<224>"
    funcOneMessage(mswk61537)
    -- Beam Magnum alpha for Hekatoncheir alpha.
    g_SItemDB = "weapon"
    g_SItemID = 200
    g_TItemDB = "weapon"
    g_TItemID = 110
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 10, 0, 0) == 1 then
    mswk61538 = "TALKFONT02/font00/I<182>"
    funcOneMessage(mswk61538)
    mswk61539 = "TALKFONT02/font00/I<225>"
    funcOneMessage(mswk61539)
    -- Crusher alpha for Bone Blade delta.
    g_SItemDB = "weapon"
    g_SItemID = 10
    g_TItemDB = "weapon"
    g_TItemID = 128
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 227, 0, 0) == 1 then
    mswk61540 = "TALKFONT02/font00/I<226>"
    funcOneMessage(mswk61540)
    mswk61541 = "TALKFONT02/font00/I<227>"
    funcOneMessage(mswk61541)
    -- Grand Blade gamma for War Sword epsilon.
    g_SItemDB = "weapon"
    g_SItemID = 227
    g_TItemDB = "weapon"
    g_TItemID = 34
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 202, 0, 0) == 1 then
    mswk61542 = "TALKFONT02/font00/I<218>"
    funcOneMessage(mswk61542)
    mswk61543 = "TALKFONT02/font00/I<227>"
    funcOneMessage(mswk61543)
    -- Beam Magnum gamma, also for War Sword epsilon.
    g_SItemDB = "weapon"
    g_SItemID = 202
    g_TItemDB = "weapon"
    g_TItemID = 34
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 3, 0, 0) == 1 then
    mswk61544 = "TALKFONT02/font00/I<228>"
    funcOneMessage(mswk61544)
    mswk61545 = "TALKFONT02/font00/I<229>"
    funcOneMessage(mswk61545)
    -- Battle Hawk delta for Dbl Rapier delta.
    g_SItemDB = "weapon"
    g_SItemID = 3
    g_TItemDB = "weapon"
    g_TItemID = 153
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 19, 0, 0) == 1 then
    mswk61546 = "TALKFONT02/font00/I<230>"
    funcOneMessage(mswk61546)
    mswk61547 = "TALKFONT02/font00/I<231>"
    funcOneMessage(mswk61547)
    -- Element Core beta for Onslaught epsilon. The table armor1 holds the cores.
    g_SItemDB = "armor1"
    g_SItemID = 19
    g_TItemDB = "weapon"
    g_TItemID = 49
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 29, 0, 0) == 1 then
    mswk61548 = "TALKFONT02/font00/I<232>"
    funcOneMessage(mswk61548)
    mswk61549 = "TALKFONT02/font00/I<233>"
    funcOneMessage(mswk61549)
    -- Long Sword epsilon for Mana Board gamma. The table armor2 holds the boards.
    g_SItemDB = "weapon"
    g_SItemID = 29
    g_TItemDB = "armor2"
    g_TItemID = 38
else
    -- Nothing on the list was found: he says so and the window closes.
    mswk61550 = "TALKFONT02/font00/I<196>"
    funcOneMessage(mswk61550)
    mswk61551 = "TALKFONT02/font00/I<197>"
    funcOneMessage(mswk61551)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
end
-- A trade was found: the player chooses whether to accept it.
if g_SItemDB ~= 0 then
    mswk61552 = "TALKFONT02/font01/I<71>"
    mswk61553 = "TALKFONT02/font02/I<72>"
    mswk61554 = "TALKFONT02/font00/I<198>"
    mswk61555 = "TALKFONT02/font00/I<199>"
    funcChoiceMessage(mswk61552, mswk61553)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    be:DMcase(0)
    funcOneMessage(mswk61554)
    -- Accepted: Dorumon's exchange script swaps the items and closes the window itself.
    be:DMsetLua("itemchange40.lua")
    be:DMcase(1)
    funcOneMessage(mswk61555)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
    be:DMswtEnd()
end
be:DMrun()

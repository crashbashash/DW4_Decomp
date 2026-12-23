-- n_weregaru_00h.lua
-- Trade talk of WereGarurumon on hard difficulty, started by hit_n_weregaru when a player hits him. He looks for
-- seven weapons and two armors and offers a fixed weapon or armor for the first one found. If the player accepts,
-- itemchange135 swaps them and sets flag 388 (the middle of the quest Trader Hall); without a fitting item he only
-- says that he is done trading.
g_SItemDB = 0
funcOpenMessage("talk", "n_weregaru", "ワーガルルモン")
-- Victor Sword alpha for Sword Break alpha. The 0 after IS is player 1: only his folder is searched.
if be:SYSctlDeviceFolder("IS", 0, "weapon", 35, 0, 0) == 1 then
    mswk61454 = "TALKFONT02/font00/I<457>"
    funcOneMessage(mswk61454)
    mswk61455 = "TALKFONT02/font00/I<458>"
    funcOneMessage(mswk61455)
    -- For itemchange135: g_SItem... is what WereGarurumon takes, g_TItem... what he gives; DB is the table, ID the
    -- row in it.
    g_SItemDB = "weapon"
    g_SItemID = 35
    g_TItemDB = "weapon"
    g_TItemID = 235
-- Denji Prince alpha for Kamikiri Maru beta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 85, 0, 0) == 1 then
    mswk61456 = "TALKFONT02/font00/I<459>"
    funcOneMessage(mswk61456)
    mswk61457 = "TALKFONT02/font00/I<460>"
    funcOneMessage(mswk61457)
    g_SItemDB = "weapon"
    g_SItemID = 85
    g_TItemDB = "weapon"
    g_TItemID = 76
-- Hekatoncheir alpha for Dyno Tooth gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 110, 0, 0) == 1 then
    mswk61458 = "TALKFONT02/font00/I<461>"
    funcOneMessage(mswk61458)
    mswk61459 = "TALKFONT02/font00/I<462>"
    funcOneMessage(mswk61459)
    g_SItemDB = "weapon"
    g_SItemID = 110
    g_TItemDB = "weapon"
    g_TItemID = 52
-- Atlas Board alpha for Onslaught alpha. In these trades armor2 holds the Boards, armor1 the Cores.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 3, 0, 0) == 1 then
    mswk61460 = "TALKFONT02/font00/I<463>"
    funcOneMessage(mswk61460)
    mswk61461 = "TALKFONT02/font00/I<464>"
    funcOneMessage(mswk61461)
    g_SItemDB = "armor2"
    g_SItemID = 3
    g_TItemDB = "weapon"
    g_TItemID = 45
-- Spirit Core alpha for Drill Bunker alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 21, 0, 0) == 1 then
    mswk61462 = "TALKFONT02/font00/I<465>"
    funcOneMessage(mswk61462)
    mswk61463 = "TALKFONT02/font00/I<466>"
    funcOneMessage(mswk61463)
    g_SItemDB = "armor1"
    g_SItemID = 21
    g_TItemDB = "weapon"
    g_TItemID = 195
-- Grand Blade beta for Beast Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 226, 0, 0) == 1 then
    mswk61464 = "TALKFONT02/font00/I<467>"
    funcOneMessage(mswk61464)
    mswk61465 = "TALKFONT02/font00/I<468>"
    funcOneMessage(mswk61465)
    g_SItemDB = "weapon"
    g_SItemID = 226
    g_TItemDB = "armor2"
    g_TItemID = 24
-- Apocalypse alpha for Meteor Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 160, 0, 0) == 1 then
    mswk61466 = "TALKFONT02/font00/I<469>"
    funcOneMessage(mswk61466)
    mswk61467 = "TALKFONT02/font00/I<470>"
    funcOneMessage(mswk61467)
    g_SItemDB = "weapon"
    g_SItemID = 160
    g_TItemDB = "armor2"
    g_TItemID = 6
-- Battle Hawk beta for Rack Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 1, 0, 0) == 1 then
    mswk61468 = "TALKFONT02/font00/I<471>"
    funcOneMessage(mswk61468)
    mswk61469 = "TALKFONT02/font00/I<472>"
    funcOneMessage(mswk61469)
    g_SItemDB = "weapon"
    g_SItemID = 1
    g_TItemDB = "armor2"
    g_TItemID = 27
-- Dragoon alpha for Infinity alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 70, 0, 0) == 1 then
    mswk61470 = "TALKFONT02/font00/I<473>"
    funcOneMessage(mswk61470)
    mswk61471 = "TALKFONT02/font00/I<474>"
    funcOneMessage(mswk61471)
    g_SItemDB = "weapon"
    g_SItemID = 70
    g_TItemDB = "weapon"
    g_TItemID = 245
-- Nothing on the list was found: he has what he wanted and sends the player to the others.
else
    mswk61472 = "TALKFONT02/font00/I<475>"
    funcOneMessage(mswk61472)
    mswk61473 = "TALKFONT02/font00/I<476>"
    funcOneMessage(mswk61473)
    funcCloseMessage("talk", "n_weregaru", "ワーガルルモン")
end
-- Still 0 when nothing was found. Otherwise the player chooses whether to trade.
if g_SItemDB ~= 0 then
    mswk61474 = "TALKFONT02/font01/I<71>"
    mswk61475 = "TALKFONT02/font02/I<72>"
    mswk61476 = "TALKFONT02/font00/I<477>"
    mswk61477 = "TALKFONT02/font00/I<478>"
    funcChoiceMessage(mswk61474, mswk61475)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- First choice, accepted: itemchange135 does the swap.
    be:DMcase(0)
    funcOneMessage(mswk61476)
    be:DMsetLua("itemchange135.lua")
    -- Second choice, declined: he complains, the window closes and nothing is swapped.
    be:DMcase(1)
    funcOneMessage(mswk61477)
    funcCloseMessage("talk", "n_weregaru", "ワーガルルモン")
    be:DMswtEnd()
end
be:DMrun()

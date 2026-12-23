-- txt_shop.lua
-- Fills the windows of the service menus with their texts, each time such a window asks for one. The window's program
-- picks the call number; the hundreds tell the menu: 1100 Data Keeper (raises values of a Digimon or Ability Chip),
-- 1200 Digi-Lab (digivolution), 1300 bank, 1400 appraiser, 1500 disk, 1600 weapon, 1700 armor, 1800 chip and 1900
-- junk shop, 2000 Card Keeper. An unknown number only gives a developers' warning.

-- Puts a text into a line of a window, aligns it and shows it. arg_1 is the window, arg_2 the line in it (both as in
-- the text's own value), arg_3 the alignment, LEFT or RIGHT.
local showText = function(text, arg_1, arg_2, arg_3)
    be:sd("TEXTCTL", nil, -1, "TEXTSET", text)
    be:sd("TEXTCTL", nil, -1, "ALIGN", arg_1 .. "/" .. arg_2 .. "/" .. arg_3)
    be:sd("TEXTCTL", nil, -1, "SWITCH", arg_1 .. "/" .. arg_2 .. "/DISPON")
end
-- 1000 and 1001: headings of the two folders a player has, one for devices and one for disks.
if be:TXTgetCallNo() == 1000 then
    mswkPRG1000 = "STWINFONT13/font000/I<251>"
    showText(mswkPRG1000, "STWINFONT13", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1001 then
    mswkPRG1001 = "STWINFONT13/font000/I<252>"
    showText(mswkPRG1001, "STWINFONT13", "font000", "LEFT")
-- From here to 11793: the Data Keeper, where Data is spent to raise values. STWINFONT12 takes the name of the menu,
-- STWINFONT13 the heading of a list.
elseif be:TXTgetCallNo() == 1100 then
    mswkPRG1100 = "STWINFONT12/font000/I<253>"
    showText(mswkPRG1100, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1101 then
    mswkPRG1101 = "STWINFONT13/font000/I<254>"
    showText(mswkPRG1101, "STWINFONT13", "font000", "LEFT")
    mswkPRG1102 = "STWINFONT35/font001/I<255>"
    showText(mswkPRG1102, "STWINFONT35", "font001", "LEFT")
-- Names of the seven values: strength, defense, wisdom, spirit, speed, most HP, most MP.
elseif be:TXTgetCallNo() == 1103 then
    mswkPRG1103 = "STWINFONT14/font000/I<256>"
    showText(mswkPRG1103, "STWINFONT14", "font000", "LEFT")
    mswkPRG1104 = "STWINFONT14/font001/I<257>"
    showText(mswkPRG1104, "STWINFONT14", "font001", "LEFT")
    mswkPRG1105 = "STWINFONT14/font002/I<258>"
    showText(mswkPRG1105, "STWINFONT14", "font002", "LEFT")
    mswkPRG1106 = "STWINFONT14/font003/I<259>"
    showText(mswkPRG1106, "STWINFONT14", "font003", "LEFT")
    mswkPRG1107 = "STWINFONT14/font004/I<260>"
    showText(mswkPRG1107, "STWINFONT14", "font004", "LEFT")
    mswkPRG1108 = "STWINFONT14/font005/I<261>"
    showText(mswkPRG1108, "STWINFONT14", "font005", "LEFT")
    mswkPRG1109 = "STWINFONT14/font006/I<262>"
    showText(mswkPRG1109, "STWINFONT14", "font006", "LEFT")
-- Heading of the list of Ability Chips. STWINFONT35 has the label for Data, here and in 1101.
elseif be:TXTgetCallNo() == 1110 then
    mswkPRG1110 = "STWINFONT13/font000/I<263>"
    showText(mswkPRG1110, "STWINFONT13", "font000", "LEFT")
    mswkPRG1111 = "STWINFONT35/font000/I<255>"
    showText(mswkPRG1111, "STWINFONT35", "font000", "LEFT")
-- First choice at the Data Keeper: raise a Digimon, raise an Ability Chip, or leave. STWINFONT29 holds the prompts,
-- explanations and choices of these menus.
elseif be:TXTgetCallNo() == 1150 then
    mswkPRG1150 = "STWINFONT29/font000/I<264>"
    showText(mswkPRG1150, "STWINFONT29", "font000", "LEFT")
    mswkPRG1151 = "STWINFONT29/font001/I<265>"
    showText(mswkPRG1151, "STWINFONT29", "font001", "LEFT")
    mswkPRG1152 = "STWINFONT29/font002/I<266>"
    showText(mswkPRG1152, "STWINFONT29", "font002", "LEFT")
elseif be:TXTgetCallNo() == 1153 then
    mswkPRG1153 = "STWINFONT29/font100/I<267>"
    showText(mswkPRG1153, "STWINFONT29", "font100", "LEFT")
-- 1154 to 1160: explanation of each of the seven values, in the same order as their names.
elseif be:TXTgetCallNo() == 1154 then
    mswkPRG1154 = "STWINFONT29/font000/I<268>"
    showText(mswkPRG1154, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1155 then
    mswkPRG1155 = "STWINFONT29/font000/I<269>"
    showText(mswkPRG1155, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1156 then
    mswkPRG1156 = "STWINFONT29/font000/I<270>"
    showText(mswkPRG1156, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1157 then
    mswkPRG1157 = "STWINFONT29/font000/I<271>"
    showText(mswkPRG1157, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1158 then
    mswkPRG1158 = "STWINFONT29/font000/I<272>"
    showText(mswkPRG1158, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1159 then
    mswkPRG1159 = "STWINFONT29/font000/I<273>"
    showText(mswkPRG1159, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1160 then
    mswkPRG1160 = "STWINFONT29/font000/I<274>"
    showText(mswkPRG1160, "STWINFONT29", "font000", "LEFT")
-- Two reasons why a value cannot be raised: too little Data, or it is at its limit already.
elseif be:TXTgetCallNo() == 1161 then
    mswkPRG1161 = "STWINFONT29/font000/I<275>"
    showText(mswkPRG1161, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1162 then
    mswkPRG1162 = "STWINFONT29/font000/I<276>"
    showText(mswkPRG1162, "STWINFONT29", "font000", "LEFT")
-- Choices for the value picked, then the question whether to raise another one and its two answers.
elseif be:TXTgetCallNo() == 1163 then
    mswkPRG1163 = "STWINFONT29/font000/I<277>"
    showText(mswkPRG1163, "STWINFONT29", "font000", "LEFT")
    mswkPRG1164 = "STWINFONT29/font001/I<278>"
    showText(mswkPRG1164, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1165 then
    mswkPRG1165 = "STWINFONT29/font000/I<279>"
    showText(mswkPRG1165, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1166 then
    mswkPRG1166 = "STWINFONT29/font000/I<280>"
    showText(mswkPRG1166, "STWINFONT29", "font000", "LEFT")
    mswkPRG1167 = "STWINFONT29/font001/I<281>"
    showText(mswkPRG1167, "STWINFONT29", "font001", "LEFT")
-- 1168 to 1172: the same steps for an Ability Chip: pick one, none there, cannot be raised, raise it or take another.
elseif be:TXTgetCallNo() == 1168 then
    mswkPRG1168 = "STWINFONT29/font100/I<282>"
    showText(mswkPRG1168, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1169 then
    mswkPRG1169 = "STWINFONT29/font000/I<283>"
    showText(mswkPRG1169, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1170 then
    mswkPRG1170 = "STWINFONT29/font000/I<284>"
    showText(mswkPRG1170, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1171 then
    mswkPRG1171 = "STWINFONT29/font000/I<285>"
    showText(mswkPRG1171, "STWINFONT29", "font000", "LEFT")
    mswkPRG1172 = "STWINFONT29/font001/I<286>"
    showText(mswkPRG1172, "STWINFONT29", "font001", "LEFT")
-- 11730 to 11760: STWINFONT41 asks to confirm the raise, one call for each of the seven values: name of the value,
-- labels for what remains and for Data, and the final question.
elseif be:TXTgetCallNo() == 11730 then
    mswkPRG11730 = "STWINFONT41/font000/I<254>"
    showText(mswkPRG11730, "STWINFONT41", "font000", "LEFT")
    mswkPRG11731 = "STWINFONT41/font001/I<256>"
    showText(mswkPRG11731, "STWINFONT41", "font001", "LEFT")
    mswkPRG11732 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11732, "STWINFONT41", "font002", "LEFT")
    mswkPRG11733 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11733, "STWINFONT41", "font003", "LEFT")
    mswkPRG11734 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11734, "STWINFONT29", "font002", "LEFT")
    -- Colours two more lines, light blue and orange, here and in the calls below. No text is put into them anywhere
    -- in this file, so what they show is not known.
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11735 then
    mswkPRG11735 = "STWINFONT41/font000/I<254>"
    showText(mswkPRG11735, "STWINFONT41", "font000", "LEFT")
    mswkPRG11736 = "STWINFONT41/font001/I<257>"
    showText(mswkPRG11736, "STWINFONT41", "font001", "LEFT")
    mswkPRG11737 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11737, "STWINFONT41", "font002", "LEFT")
    mswkPRG11738 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11738, "STWINFONT41", "font003", "LEFT")
    mswkPRG11739 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11739, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11740 then
    mswkPRG11740 = "STWINFONT41/font000/I<254>"
    showText(mswkPRG11740, "STWINFONT41", "font000", "LEFT")
    mswkPRG11741 = "STWINFONT41/font001/I<258>"
    showText(mswkPRG11741, "STWINFONT41", "font001", "LEFT")
    mswkPRG11742 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11742, "STWINFONT41", "font002", "LEFT")
    mswkPRG11743 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11743, "STWINFONT41", "font003", "LEFT")
    mswkPRG11744 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11744, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11745 then
    mswkPRG11745 = "STWINFONT41/font000/I<254>"
    showText(mswkPRG11745, "STWINFONT41", "font000", "LEFT")
    mswkPRG11746 = "STWINFONT41/font001/I<259>"
    showText(mswkPRG11746, "STWINFONT41", "font001", "LEFT")
    mswkPRG11747 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11747, "STWINFONT41", "font002", "LEFT")
    mswkPRG11748 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11748, "STWINFONT41", "font003", "LEFT")
    mswkPRG11749 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11749, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11750 then
    mswkPRG11750 = "STWINFONT41/font000/I<254>"
    showText(mswkPRG11750, "STWINFONT41", "font000", "LEFT")
    mswkPRG11751 = "STWINFONT41/font001/I<260>"
    showText(mswkPRG11751, "STWINFONT41", "font001", "LEFT")
    mswkPRG11752 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11752, "STWINFONT41", "font002", "LEFT")
    mswkPRG11753 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11753, "STWINFONT41", "font003", "LEFT")
    mswkPRG11754 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11754, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11755 then
    mswkPRG11755 = "STWINFONT41/font000/I<254>"
    showText(mswkPRG11755, "STWINFONT41", "font000", "LEFT")
    mswkPRG11756 = "STWINFONT41/font001/I<261>"
    showText(mswkPRG11756, "STWINFONT41", "font001", "LEFT")
    mswkPRG11757 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11757, "STWINFONT41", "font002", "LEFT")
    mswkPRG11758 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11758, "STWINFONT41", "font003", "LEFT")
    mswkPRG11759 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11759, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11760 then
    mswkPRG11760 = "STWINFONT41/font000/I<254>"
    showText(mswkPRG11760, "STWINFONT41", "font000", "LEFT")
    mswkPRG11761 = "STWINFONT41/font001/I<262>"
    showText(mswkPRG11761, "STWINFONT41", "font001", "LEFT")
    mswkPRG11762 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11762, "STWINFONT41", "font002", "LEFT")
    mswkPRG11763 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11763, "STWINFONT41", "font003", "LEFT")
    mswkPRG11764 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11764, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
-- 11765 to 11793: the same window without its heading, for eight values: strength, wisdom, spirit, speed and four
-- resistances. That they are the Ability Chip's is likely, but not stated here.
elseif be:TXTgetCallNo() == 11765 then
    mswkPRG11765 = "STWINFONT41/font001/I<256>"
    showText(mswkPRG11765, "STWINFONT41", "font001", "LEFT")
    mswkPRG11766 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11766, "STWINFONT41", "font002", "LEFT")
    mswkPRG11767 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11767, "STWINFONT41", "font003", "LEFT")
    mswkPRG11768 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11768, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11769 then
    mswkPRG11769 = "STWINFONT41/font001/I<258>"
    showText(mswkPRG11769, "STWINFONT41", "font001", "LEFT")
    mswkPRG11770 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11770, "STWINFONT41", "font002", "LEFT")
    mswkPRG11771 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11771, "STWINFONT41", "font003", "LEFT")
    mswkPRG11772 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11772, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11773 then
    mswkPRG11773 = "STWINFONT41/font001/I<259>"
    showText(mswkPRG11773, "STWINFONT41", "font001", "LEFT")
    mswkPRG11774 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11774, "STWINFONT41", "font002", "LEFT")
    mswkPRG11775 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11775, "STWINFONT41", "font003", "LEFT")
    mswkPRG11776 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11776, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11777 then
    mswkPRG11777 = "STWINFONT41/font001/I<260>"
    showText(mswkPRG11777, "STWINFONT41", "font001", "LEFT")
    mswkPRG11778 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11778, "STWINFONT41", "font002", "LEFT")
    mswkPRG11779 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11779, "STWINFONT41", "font003", "LEFT")
    mswkPRG11780 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11780, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11781 then
    mswkPRG11781 = "STWINFONT41/font001/I<290>"
    showText(mswkPRG11781, "STWINFONT41", "font001", "LEFT")
    mswkPRG11782 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11782, "STWINFONT41", "font002", "LEFT")
    mswkPRG11783 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11783, "STWINFONT41", "font003", "LEFT")
    mswkPRG11784 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11784, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11785 then
    mswkPRG11785 = "STWINFONT41/font001/I<291>"
    showText(mswkPRG11785, "STWINFONT41", "font001", "LEFT")
    mswkPRG11786 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11786, "STWINFONT41", "font002", "LEFT")
    mswkPRG11787 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11787, "STWINFONT41", "font003", "LEFT")
    mswkPRG11788 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11788, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11789 then
    mswkPRG11789 = "STWINFONT41/font001/I<292>"
    showText(mswkPRG11789, "STWINFONT41", "font001", "LEFT")
    mswkPRG11790 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11790, "STWINFONT41", "font002", "LEFT")
    mswkPRG11791 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11791, "STWINFONT41", "font003", "LEFT")
    mswkPRG11792 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11792, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
elseif be:TXTgetCallNo() == 11793 then
    mswkPRG11793 = "STWINFONT41/font001/I<293>"
    showText(mswkPRG11793, "STWINFONT41", "font001", "LEFT")
    mswkPRG11794 = "STWINFONT41/font002/I<287>"
    showText(mswkPRG11794, "STWINFONT41", "font002", "LEFT")
    mswkPRG11795 = "STWINFONT41/font003/I<288>"
    showText(mswkPRG11795, "STWINFONT41", "font003", "LEFT")
    mswkPRG11796 = "STWINFONT29/font002/I<289>"
    showText(mswkPRG11796, "STWINFONT29", "font002", "LEFT")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font011/V<0.0, 0.96, 1.0>")
    be:sd("TEXTCTL", nil, -1, "COLOR", "STWINFONT41/font012/V<0.94, 0.4, 0.25>")
-- From here to 1275: the Digi-Lab, where a Digimon digivolves and weapon units are exchanged.
elseif be:TXTgetCallNo() == 1200 then
    mswkPRG1200 = "STWINFONT12/font000/I<294>"
    showText(mswkPRG1200, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1201 then
    mswkPRG1201 = "STWINFONT13/font001/I<295>"
    showText(mswkPRG1201, "STWINFONT13", "font001", "LEFT")
-- Labels of the details page: most HP and MP, the five other values, then the nine skills with weapon kinds and
-- techniques.
elseif be:TXTgetCallNo() == 1202 then
    mswkPRG1202 = "STWINFONT22/font000/I<261>"
    showText(mswkPRG1202, "STWINFONT22", "font000", "LEFT")
    mswkPRG1203 = "STWINFONT22/font001/I<262>"
    showText(mswkPRG1203, "STWINFONT22", "font001", "LEFT")
    mswkPRG1204 = "STWINFONT22/font010/I<256>"
    showText(mswkPRG1204, "STWINFONT22", "font010", "LEFT")
    mswkPRG1205 = "STWINFONT22/font011/I<257>"
    showText(mswkPRG1205, "STWINFONT22", "font011", "LEFT")
    mswkPRG1206 = "STWINFONT22/font012/I<258>"
    showText(mswkPRG1206, "STWINFONT22", "font012", "LEFT")
    mswkPRG1207 = "STWINFONT22/font013/I<259>"
    showText(mswkPRG1207, "STWINFONT22", "font013", "LEFT")
    mswkPRG1208 = "STWINFONT22/font014/I<260>"
    showText(mswkPRG1208, "STWINFONT22", "font014", "LEFT")
    mswkPRG1209 = "STWINFONT22/font020/I<296>"
    showText(mswkPRG1209, "STWINFONT22", "font020", "LEFT")
    mswkPRG1210 = "STWINFONT22/font021/I<297>"
    showText(mswkPRG1210, "STWINFONT22", "font021", "LEFT")
    mswkPRG1211 = "STWINFONT22/font022/I<298>"
    showText(mswkPRG1211, "STWINFONT22", "font022", "LEFT")
    mswkPRG1212 = "STWINFONT22/font023/I<299>"
    showText(mswkPRG1212, "STWINFONT22", "font023", "LEFT")
    mswkPRG1213 = "STWINFONT22/font024/I<300>"
    showText(mswkPRG1213, "STWINFONT22", "font024", "LEFT")
    mswkPRG1214 = "STWINFONT22/font025/I<301>"
    showText(mswkPRG1214, "STWINFONT22", "font025", "LEFT")
    mswkPRG1215 = "STWINFONT22/font026/I<302>"
    showText(mswkPRG1215, "STWINFONT22", "font026", "LEFT")
    mswkPRG1216 = "STWINFONT22/font027/I<303>"
    showText(mswkPRG1216, "STWINFONT22", "font027", "LEFT")
    mswkPRG1217 = "STWINFONT22/font028/I<304>"
    showText(mswkPRG1217, "STWINFONT22", "font028", "LEFT")
-- STWINFONT37: heading for the digivolve techniques, and the label for details.
elseif be:TXTgetCallNo() == 1218 then
    mswkPRG1218 = "STWINFONT37/font000/I<305>"
    showText(mswkPRG1218, "STWINFONT37", "font000", "LEFT")
    mswkPRG1219 = "STWINFONT37/font001/I<295>"
    showText(mswkPRG1219, "STWINFONT37", "font001", "LEFT")
-- Asks which Digimon to adjust, offers digivolving or exchanging a weapon unit, or says that nobody can digivolve.
elseif be:TXTgetCallNo() == 1250 then
    mswkPRG1250 = "TALKFONT01/font00/I<306>"
    showText(mswkPRG1250, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 1251 then
    mswkPRG1251 = "TALKFONT01/font01/I<307>"
    showText(mswkPRG1251, "TALKFONT01", "font01", "LEFT")
    mswkPRG1252 = "TALKFONT01/font02/I<308>"
    showText(mswkPRG1252, "TALKFONT01", "font02", "LEFT")
elseif be:TXTgetCallNo() == 1253 then
    mswkPRG1253 = "TALKFONT01/font00/I<309>"
    showText(mswkPRG1253, "TALKFONT01", "font00", "LEFT")
-- 1254 to 1260: choosing the digivolve technique, with the warning that all items of this Digimon will be reset.
elseif be:TXTgetCallNo() == 1254 then
    mswkPRG1254 = "STWINFONT29/font100/I<310>"
    showText(mswkPRG1254, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1255 then
    mswkPRG1255 = "STWINFONT29/font000/I<311>"
    showText(mswkPRG1255, "STWINFONT29", "font000", "LEFT")
    mswkPRG1256 = "STWINFONT29/font001/I<312>"
    showText(mswkPRG1256, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1257 then
    mswkPRG1257 = "STWINFONT29/font000/I<313>"
    showText(mswkPRG1257, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1258 then
    mswkPRG1258 = "STWINFONT29/font000/I<314>"
    showText(mswkPRG1258, "STWINFONT29", "font000", "LEFT")
    mswkPRG1259 = "STWINFONT29/font001/I<315>"
    showText(mswkPRG1259, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1260 then
    mswkPRG1260 = "STWINFONT29/font100/I<316>"
    showText(mswkPRG1260, "STWINFONT29", "font100", "LEFT")
-- 1261 to 1266: whether to set the new form's equipment, and whether to adjust another Digimon.
elseif be:TXTgetCallNo() == 1261 then
    mswkPRG1261 = "TALKFONT01/font00/I<317>"
    showText(mswkPRG1261, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 1262 then
    mswkPRG1262 = "TALKFONT01/font01/I<318>"
    showText(mswkPRG1262, "TALKFONT01", "font01", "LEFT")
    mswkPRG1263 = "TALKFONT01/font02/I<319>"
    showText(mswkPRG1263, "TALKFONT01", "font02", "LEFT")
elseif be:TXTgetCallNo() == 1264 then
    mswkPRG1264 = "TALKFONT01/font00/I<320>"
    showText(mswkPRG1264, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 1265 then
    mswkPRG1265 = "TALKFONT01/font01/I<321>"
    showText(mswkPRG1265, "TALKFONT01", "font01", "LEFT")
    mswkPRG1266 = "TALKFONT01/font02/I<322>"
    showText(mswkPRG1266, "TALKFONT01", "font02", "LEFT")
-- 1267 to 1275: last confirmation before the change, registering the chosen items, and the messages when the access
-- is done or there was nothing to do.
elseif be:TXTgetCallNo() == 1267 then
    mswkPRG1267 = "TALKFONT01/font00/I<323>"
    showText(mswkPRG1267, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 1268 then
    mswkPRG1268 = "TALKFONT01/font01/I<324>"
    showText(mswkPRG1268, "TALKFONT01", "font01", "LEFT")
    mswkPRG1269 = "TALKFONT01/font02/I<325>"
    showText(mswkPRG1269, "TALKFONT01", "font02", "LEFT")
elseif be:TXTgetCallNo() == 1270 then
    mswkPRG1270 = "STWINFONT29/font000/I<326>"
    showText(mswkPRG1270, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1271 then
    mswkPRG1271 = "STWINFONT29/font000/I<327>"
    showText(mswkPRG1271, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1272 then
    mswkPRG1272 = "STWINFONT29/font000/I<318>"
    showText(mswkPRG1272, "STWINFONT29", "font000", "LEFT")
    mswkPRG1273 = "STWINFONT29/font001/I<319>"
    showText(mswkPRG1273, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1274 then
    mswkPRG1274 = "TALKFONT01/font00/I<328>"
    showText(mswkPRG1274, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 1275 then
    mswkPRG1275 = "TALKFONT01/font00/I<329>"
    showText(mswkPRG1275, "TALKFONT01", "font00", "LEFT")
-- From here to 1378: the bank. STWINFONT36 has the labels beside the sums of money.
elseif be:TXTgetCallNo() == 1300 then
    mswkPRG1300 = "STWINFONT12/font000/I<330>"
    showText(mswkPRG1300, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1301 then
    mswkPRG1301 = "STWINFONT36/font000/I<331>"
    showText(mswkPRG1301, "STWINFONT36", "font000", "LEFT")
    mswkPRG1302 = "STWINFONT36/font001/I<332>"
    showText(mswkPRG1302, "STWINFONT36", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1303 then
    mswkPRG1303 = "STWINFONT13/font000/I<333>"
    showText(mswkPRG1303, "STWINFONT13", "font000", "LEFT")
-- First choice at the bank: two services, or back to the Main Lobby.
elseif be:TXTgetCallNo() == 1350 then
    mswkPRG1350 = "STWINFONT29/font000/I<334>"
    showText(mswkPRG1350, "STWINFONT29", "font000", "LEFT")
    mswkPRG1351 = "STWINFONT29/font001/I<335>"
    showText(mswkPRG1351, "STWINFONT29", "font001", "LEFT")
    mswkPRG1352 = "STWINFONT29/font002/I<266>"
    showText(mswkPRG1352, "STWINFONT29", "font002", "LEFT")
-- 1353 to 1374: the bank's prompts, answers and messages: item or BITS, what and how much to deposit or withdraw,
-- bank or folder full, nothing deposited, and whether to do another transaction.
elseif be:TXTgetCallNo() == 1353 then
    mswkPRG1353 = "STWINFONT29/font000/I<336>"
    showText(mswkPRG1353, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1354 then
    mswkPRG1354 = "STWINFONT29/font000/I<337>"
    showText(mswkPRG1354, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1355 then
    mswkPRG1355 = "STWINFONT29/font000/I<338>"
    showText(mswkPRG1355, "STWINFONT29", "font000", "LEFT")
    mswkPRG1356 = "STWINFONT29/font001/I<339>"
    showText(mswkPRG1356, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1357 then
    mswkPRG1357 = "STWINFONT29/font100/I<340>"
    showText(mswkPRG1357, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1358 then
    mswkPRG1358 = "STWINFONT29/font000/I<341>"
    showText(mswkPRG1358, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1359 then
    mswkPRG1359 = "STWINFONT29/font100/I<342>"
    showText(mswkPRG1359, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1360 then
    mswkPRG1360 = "STWINFONT29/font100/I<343>"
    showText(mswkPRG1360, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1361 then
    mswkPRG1361 = "STWINFONT29/font000/I<344>"
    showText(mswkPRG1361, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1362 then
    mswkPRG1362 = "STWINFONT29/font000/I<345>"
    showText(mswkPRG1362, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1363 then
    mswkPRG1363 = "STWINFONT29/font001/I<346>"
    showText(mswkPRG1363, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1364 then
    mswkPRG1364 = "STWINFONT29/font100/I<347>"
    showText(mswkPRG1364, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1365 then
    mswkPRG1365 = "STWINFONT29/font000/I<348>"
    showText(mswkPRG1365, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1366 then
    mswkPRG1366 = "STWINFONT29/font100/I<349>"
    showText(mswkPRG1366, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1367 then
    mswkPRG1367 = "STWINFONT29/font100/I<350>"
    showText(mswkPRG1367, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1368 then
    mswkPRG1368 = "STWINFONT29/font000/I<351>"
    showText(mswkPRG1368, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1369 then
    mswkPRG1369 = "STWINFONT29/font000/I<352>"
    showText(mswkPRG1369, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1370 then
    mswkPRG1370 = "STWINFONT29/font001/I<346>"
    showText(mswkPRG1370, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1371 then
    mswkPRG1371 = "STWINFONT29/font000/I<353>"
    showText(mswkPRG1371, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1372 then
    mswkPRG1372 = "STWINFONT29/font000/I<354>"
    showText(mswkPRG1372, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1373 then
    mswkPRG1373 = "STWINFONT29/font001/I<355>"
    showText(mswkPRG1373, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1374 then
    mswkPRG1374 = "STWINFONT29/font000/I<356>"
    showText(mswkPRG1374, "STWINFONT29", "font000", "LEFT")
-- 1375 and 1378: the money labels of 1301 again, once with a third label between the two, once the first alone.
elseif be:TXTgetCallNo() == 1375 then
    mswkPRG1375 = "STWINFONT36/font000/I<331>"
    showText(mswkPRG1375, "STWINFONT36", "font000", "LEFT")
    mswkPRG1376 = "STWINFONT36/font001/I<357>"
    showText(mswkPRG1376, "STWINFONT36", "font001", "LEFT")
    mswkPRG1377 = "STWINFONT36/font002/I<332>"
    showText(mswkPRG1377, "STWINFONT36", "font002", "LEFT")
elseif be:TXTgetCallNo() == 1378 then
    mswkPRG1378 = "STWINFONT36/font000/I<331>"
    showText(mswkPRG1378, "STWINFONT36", "font000", "LEFT")
-- 1400 to 1457: the appraiser: name, choice of the item, too few BITS, the question whether to pay 300 BITS with its
-- answers, and whether to appraise another item.
elseif be:TXTgetCallNo() == 1400 then
    mswkPRG1400 = "STWINFONT12/font000/I<358>"
    showText(mswkPRG1400, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1450 then
    mswkPRG1450 = "STWINFONT29/font100/I<359>"
    showText(mswkPRG1450, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1451 then
    mswkPRG1451 = "STWINFONT29/font000/I<360>"
    showText(mswkPRG1451, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1452 then
    mswkPRG1452 = "STWINFONT29/font000/I<361>"
    showText(mswkPRG1452, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1453 then
    mswkPRG1453 = "STWINFONT29/font000/I<362>"
    showText(mswkPRG1453, "STWINFONT29", "font000", "LEFT")
    mswkPRG1454 = "STWINFONT29/font001/I<363>"
    showText(mswkPRG1454, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1455 then
    mswkPRG1455 = "STWINFONT29/font000/I<364>"
    showText(mswkPRG1455, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1456 then
    mswkPRG1456 = "STWINFONT29/font000/I<354>"
    showText(mswkPRG1456, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1457 then
    mswkPRG1457 = "STWINFONT29/font001/I<365>"
    showText(mswkPRG1457, "STWINFONT29", "font001", "LEFT")
-- 1500, 1600, 1700 and 1800 begin four menus built alike, with many texts in common: disk shop, weapon shop, armor
-- shop and chip shop, in this order.
elseif be:TXTgetCallNo() == 1500 then
    mswkPRG1500 = "STWINFONT12/font000/I<366>"
    showText(mswkPRG1500, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1501 then
    mswkPRG1501 = "STWINFONT13/font000/I<366>"
    showText(mswkPRG1501, "STWINFONT13", "font000", "LEFT")
-- STWINFONT32 here and STWINFONT30 below get the same labels: one text twice, aligned to the right, which is empty in
-- the text list, and 'How many?' to the left.
elseif be:TXTgetCallNo() == 1502 then
    mswkPRG1502 = "STWINFONT32/font010/I<367>"
    showText(mswkPRG1502, "STWINFONT32", "font010", "RIGHT")
    mswkPRG1503 = "STWINFONT32/font021/I<367>"
    showText(mswkPRG1503, "STWINFONT32", "font021", "RIGHT")
    mswkPRG1504 = "STWINFONT32/font020/I<368>"
    showText(mswkPRG1504, "STWINFONT32", "font020", "LEFT")
elseif be:TXTgetCallNo() == 1505 then
    mswkPRG1505 = "STWINFONT30/font010/I<367>"
    showText(mswkPRG1505, "STWINFONT30", "font010", "RIGHT")
    mswkPRG1506 = "STWINFONT30/font021/I<367>"
    showText(mswkPRG1506, "STWINFONT30", "font021", "RIGHT")
    mswkPRG1507 = "STWINFONT30/font020/I<368>"
    showText(mswkPRG1507, "STWINFONT30", "font020", "LEFT")
-- First choice of this menu: two services, or back to the Main Lobby. The second service has the same text in all
-- four menus.
elseif be:TXTgetCallNo() == 1550 then
    mswkPRG1550 = "STWINFONT29/font000/I<369>"
    showText(mswkPRG1550, "STWINFONT29", "font000", "LEFT")
    mswkPRG1551 = "STWINFONT29/font001/I<370>"
    showText(mswkPRG1551, "STWINFONT29", "font001", "LEFT")
    mswkPRG1552 = "STWINFONT29/font002/I<266>"
    showText(mswkPRG1552, "STWINFONT29", "font002", "LEFT")
-- 1553 to 1572: prompts, answers and messages for buying disks and selling items: pick, confirm, another one, stay or
-- leave, too few BITS, folder full, how many. Many come back in the next three menus.
elseif be:TXTgetCallNo() == 1553 then
    mswkPRG1553 = "STWINFONT29/font100/I<371>"
    showText(mswkPRG1553, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1554 then
    mswkPRG1554 = "STWINFONT29/font100/I<372>"
    showText(mswkPRG1554, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1555 then
    mswkPRG1555 = "STWINFONT29/font000/I<373>"
    showText(mswkPRG1555, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1556 then
    mswkPRG1556 = "STWINFONT29/font000/I<374>"
    showText(mswkPRG1556, "STWINFONT29", "font000", "LEFT")
    mswkPRG1557 = "STWINFONT29/font001/I<375>"
    showText(mswkPRG1557, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1558 then
    mswkPRG1558 = "STWINFONT29/font000/I<376>"
    showText(mswkPRG1558, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1559 then
    mswkPRG1559 = "STWINFONT29/font000/I<377>"
    showText(mswkPRG1559, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1560 then
    mswkPRG1560 = "STWINFONT29/font001/I<378>"
    showText(mswkPRG1560, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1561 then
    mswkPRG1561 = "STWINFONT29/font000/I<379>"
    showText(mswkPRG1561, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1562 then
    mswkPRG1562 = "STWINFONT29/font000/I<380>"
    showText(mswkPRG1562, "STWINFONT29", "font000", "LEFT")
    mswkPRG1563 = "STWINFONT29/font001/I<381>"
    showText(mswkPRG1563, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1564 then
    mswkPRG1564 = "STWINFONT29/font000/I<382>"
    showText(mswkPRG1564, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1565 then
    mswkPRG1565 = "STWINFONT29/font000/I<383>"
    showText(mswkPRG1565, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1566 then
    mswkPRG1566 = "STWINFONT29/font001/I<378>"
    showText(mswkPRG1566, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1567 then
    mswkPRG1567 = "STWINFONT29/font000/I<384>"
    showText(mswkPRG1567, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1568 then
    mswkPRG1568 = "STWINFONT29/font000/I<385>"
    showText(mswkPRG1568, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1569 then
    mswkPRG1569 = "STWINFONT29/font001/I<386>"
    showText(mswkPRG1569, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1570 then
    mswkPRG1570 = "STWINFONT29/font000/I<387>"
    showText(mswkPRG1570, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1571 then
    mswkPRG1571 = "STWINFONT29/font000/I<388>"
    showText(mswkPRG1571, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1572 then
    mswkPRG1572 = "STWINFONT29/font100/I<389>"
    showText(mswkPRG1572, "STWINFONT29", "font100", "LEFT")
-- Two texts go into line font000, so the first is replaced at once by the name of the device folder; the disk folder
-- stands below it.
elseif be:TXTgetCallNo() == 1573 then
    mswkPRG1573 = "STWINFONT29/font000/I<390>"
    showText(mswkPRG1573, "STWINFONT29", "font000", "LEFT")
    mswkPRG1574 = "STWINFONT29/font000/I<251>"
    showText(mswkPRG1574, "STWINFONT29", "font000", "LEFT")
    mswkPRG1575 = "STWINFONT29/font001/I<252>"
    showText(mswkPRG1575, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1576 then
    mswkPRG1576 = "STWINFONT29/font000/I<391>"
    showText(mswkPRG1576, "STWINFONT29", "font000", "LEFT")
-- Second of the four menus built alike: name, heading, first choice, then its prompts and messages.
elseif be:TXTgetCallNo() == 1600 then
    mswkPRG1600 = "STWINFONT12/font000/I<392>"
    showText(mswkPRG1600, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1601 then
    mswkPRG1601 = "STWINFONT13/font000/I<392>"
    showText(mswkPRG1601, "STWINFONT13", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1602 then
    mswkPRG1602 = "STWINFONT30/font020/I<368>"
    showText(mswkPRG1602, "STWINFONT30", "font020", "LEFT")
elseif be:TXTgetCallNo() == 1650 then
    mswkPRG1650 = "STWINFONT29/font000/I<393>"
    showText(mswkPRG1650, "STWINFONT29", "font000", "LEFT")
    mswkPRG1651 = "STWINFONT29/font001/I<370>"
    showText(mswkPRG1651, "STWINFONT29", "font001", "LEFT")
    mswkPRG1652 = "STWINFONT29/font002/I<266>"
    showText(mswkPRG1652, "STWINFONT29", "font002", "LEFT")
elseif be:TXTgetCallNo() == 1653 then
    mswkPRG1653 = "STWINFONT29/font100/I<394>"
    showText(mswkPRG1653, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1654 then
    mswkPRG1654 = "STWINFONT29/font100/I<372>"
    showText(mswkPRG1654, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1655 then
    mswkPRG1655 = "STWINFONT29/font000/I<395>"
    showText(mswkPRG1655, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1656 then
    mswkPRG1656 = "STWINFONT29/font000/I<396>"
    showText(mswkPRG1656, "STWINFONT29", "font000", "LEFT")
    mswkPRG1657 = "STWINFONT29/font001/I<397>"
    showText(mswkPRG1657, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1658 then
    mswkPRG1658 = "STWINFONT29/font000/I<398>"
    showText(mswkPRG1658, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1659 then
    mswkPRG1659 = "STWINFONT29/font000/I<377>"
    showText(mswkPRG1659, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1660 then
    mswkPRG1660 = "STWINFONT29/font001/I<378>"
    showText(mswkPRG1660, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1661 then
    mswkPRG1661 = "STWINFONT29/font000/I<379>"
    showText(mswkPRG1661, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1662 then
    mswkPRG1662 = "STWINFONT29/font000/I<380>"
    showText(mswkPRG1662, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1663 then
    mswkPRG1663 = "STWINFONT29/font001/I<381>"
    showText(mswkPRG1663, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1664 then
    mswkPRG1664 = "STWINFONT29/font000/I<382>"
    showText(mswkPRG1664, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1665 then
    mswkPRG1665 = "STWINFONT29/font000/I<383>"
    showText(mswkPRG1665, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1666 then
    mswkPRG1666 = "STWINFONT29/font001/I<378>"
    showText(mswkPRG1666, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1667 then
    mswkPRG1667 = "STWINFONT29/font000/I<399>"
    showText(mswkPRG1667, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1668 then
    mswkPRG1668 = "STWINFONT29/font000/I<385>"
    showText(mswkPRG1668, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1669 then
    mswkPRG1669 = "STWINFONT29/font001/I<400>"
    showText(mswkPRG1669, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1670 then
    mswkPRG1670 = "STWINFONT29/font000/I<401>"
    showText(mswkPRG1670, "STWINFONT29", "font000", "LEFT")
-- Third of the four menus built alike.
elseif be:TXTgetCallNo() == 1700 then
    mswkPRG1700 = "STWINFONT12/font000/I<402>"
    showText(mswkPRG1700, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1701 then
    mswkPRG1701 = "STWINFONT13/font000/I<402>"
    showText(mswkPRG1701, "STWINFONT13", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1702 then
    mswkPRG1702 = "STWINFONT30/font020/I<368>"
    showText(mswkPRG1702, "STWINFONT30", "font020", "LEFT")
elseif be:TXTgetCallNo() == 1750 then
    mswkPRG1750 = "STWINFONT29/font000/I<403>"
    showText(mswkPRG1750, "STWINFONT29", "font000", "LEFT")
    mswkPRG1751 = "STWINFONT29/font001/I<370>"
    showText(mswkPRG1751, "STWINFONT29", "font001", "LEFT")
    mswkPRG1752 = "STWINFONT29/font002/I<266>"
    showText(mswkPRG1752, "STWINFONT29", "font002", "LEFT")
elseif be:TXTgetCallNo() == 1753 then
    mswkPRG1753 = "STWINFONT29/font100/I<404>"
    showText(mswkPRG1753, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1754 then
    mswkPRG1754 = "STWINFONT29/font100/I<372>"
    showText(mswkPRG1754, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1755 then
    mswkPRG1755 = "STWINFONT29/font000/I<405>"
    showText(mswkPRG1755, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1756 then
    mswkPRG1756 = "STWINFONT29/font000/I<406>"
    showText(mswkPRG1756, "STWINFONT29", "font000", "LEFT")
    mswkPRG1757 = "STWINFONT29/font001/I<407>"
    showText(mswkPRG1757, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1758 then
    mswkPRG1758 = "STWINFONT29/font000/I<408>"
    showText(mswkPRG1758, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1759 then
    mswkPRG1759 = "STWINFONT29/font000/I<377>"
    showText(mswkPRG1759, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1760 then
    mswkPRG1760 = "STWINFONT29/font001/I<378>"
    showText(mswkPRG1760, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1761 then
    mswkPRG1761 = "STWINFONT29/font000/I<379>"
    showText(mswkPRG1761, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1762 then
    mswkPRG1762 = "STWINFONT29/font000/I<380>"
    showText(mswkPRG1762, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1763 then
    mswkPRG1763 = "STWINFONT29/font001/I<381>"
    showText(mswkPRG1763, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1764 then
    mswkPRG1764 = "STWINFONT29/font000/I<382>"
    showText(mswkPRG1764, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1765 then
    mswkPRG1765 = "STWINFONT29/font000/I<383>"
    showText(mswkPRG1765, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1766 then
    mswkPRG1766 = "STWINFONT29/font001/I<378>"
    showText(mswkPRG1766, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1767 then
    mswkPRG1767 = "STWINFONT29/font000/I<409>"
    showText(mswkPRG1767, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1768 then
    mswkPRG1768 = "STWINFONT29/font000/I<385>"
    showText(mswkPRG1768, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1769 then
    mswkPRG1769 = "STWINFONT29/font001/I<410>"
    showText(mswkPRG1769, "STWINFONT29", "font001", "LEFT")
-- Fourth of the four menus built alike.
elseif be:TXTgetCallNo() == 1800 then
    mswkPRG1800 = "STWINFONT12/font000/I<411>"
    showText(mswkPRG1800, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1801 then
    mswkPRG1801 = "STWINFONT13/font000/I<411>"
    showText(mswkPRG1801, "STWINFONT13", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1802 then
    mswkPRG1802 = "STWINFONT30/font020/I<368>"
    showText(mswkPRG1802, "STWINFONT30", "font020", "LEFT")
elseif be:TXTgetCallNo() == 1850 then
    mswkPRG1850 = "STWINFONT29/font000/I<412>"
    showText(mswkPRG1850, "STWINFONT29", "font000", "LEFT")
    mswkPRG1851 = "STWINFONT29/font001/I<370>"
    showText(mswkPRG1851, "STWINFONT29", "font001", "LEFT")
    mswkPRG1852 = "STWINFONT29/font002/I<266>"
    showText(mswkPRG1852, "STWINFONT29", "font002", "LEFT")
elseif be:TXTgetCallNo() == 1853 then
    mswkPRG1853 = "STWINFONT29/font100/I<413>"
    showText(mswkPRG1853, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1854 then
    mswkPRG1854 = "STWINFONT29/font100/I<372>"
    showText(mswkPRG1854, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1855 then
    mswkPRG1855 = "STWINFONT29/font000/I<414>"
    showText(mswkPRG1855, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1856 then
    mswkPRG1856 = "STWINFONT29/font000/I<415>"
    showText(mswkPRG1856, "STWINFONT29", "font000", "LEFT")
    mswkPRG1857 = "STWINFONT29/font001/I<416>"
    showText(mswkPRG1857, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1858 then
    mswkPRG1858 = "STWINFONT29/font000/I<417>"
    showText(mswkPRG1858, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1859 then
    mswkPRG1859 = "STWINFONT29/font000/I<377>"
    showText(mswkPRG1859, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1860 then
    mswkPRG1860 = "STWINFONT29/font001/I<378>"
    showText(mswkPRG1860, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1861 then
    mswkPRG1861 = "STWINFONT29/font000/I<379>"
    showText(mswkPRG1861, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1862 then
    mswkPRG1862 = "STWINFONT29/font000/I<380>"
    showText(mswkPRG1862, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1863 then
    mswkPRG1863 = "STWINFONT29/font001/I<381>"
    showText(mswkPRG1863, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1864 then
    mswkPRG1864 = "STWINFONT29/font000/I<382>"
    showText(mswkPRG1864, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1865 then
    mswkPRG1865 = "STWINFONT29/font000/I<383>"
    showText(mswkPRG1865, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1866 then
    mswkPRG1866 = "STWINFONT29/font001/I<378>"
    showText(mswkPRG1866, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1867 then
    mswkPRG1867 = "STWINFONT29/font000/I<418>"
    showText(mswkPRG1867, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1868 then
    mswkPRG1868 = "STWINFONT29/font000/I<385>"
    showText(mswkPRG1868, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1869 then
    mswkPRG1869 = "STWINFONT29/font001/I<419>"
    showText(mswkPRG1869, "STWINFONT29", "font001", "LEFT")
-- 1900 to 1970: MetalEtemon's junk shop, a menu of similar form, but with services of its own: donating BITS to him
-- and buying junk parts. 1970 says that the development of an item will start.
elseif be:TXTgetCallNo() == 1900 then
    mswkPRG1900 = "STWINFONT12/font000/I<420>"
    showText(mswkPRG1900, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1901 then
    mswkPRG1901 = "STWINFONT13/font000/I<420>"
    showText(mswkPRG1901, "STWINFONT13", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1950 then
    mswkPRG1950 = "STWINFONT29/font000/I<421>"
    showText(mswkPRG1950, "STWINFONT29", "font000", "LEFT")
    mswkPRG1951 = "STWINFONT29/font001/I<422>"
    showText(mswkPRG1951, "STWINFONT29", "font001", "LEFT")
    mswkPRG1952 = "STWINFONT29/font002/I<266>"
    showText(mswkPRG1952, "STWINFONT29", "font002", "LEFT")
elseif be:TXTgetCallNo() == 1953 then
    mswkPRG1953 = "STWINFONT29/font100/I<423>"
    showText(mswkPRG1953, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1954 then
    mswkPRG1954 = "STWINFONT29/font000/I<424>"
    showText(mswkPRG1954, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1955 then
    mswkPRG1955 = "STWINFONT29/font000/I<425>"
    showText(mswkPRG1955, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1956 then
    mswkPRG1956 = "STWINFONT29/font001/I<426>"
    showText(mswkPRG1956, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1957 then
    mswkPRG1957 = "STWINFONT29/font000/I<427>"
    showText(mswkPRG1957, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1958 then
    mswkPRG1958 = "STWINFONT29/font000/I<377>"
    showText(mswkPRG1958, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1959 then
    mswkPRG1959 = "STWINFONT29/font001/I<378>"
    showText(mswkPRG1959, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1960 then
    mswkPRG1960 = "STWINFONT29/font100/I<428>"
    showText(mswkPRG1960, "STWINFONT29", "font100", "LEFT")
elseif be:TXTgetCallNo() == 1961 then
    mswkPRG1961 = "STWINFONT29/font000/I<429>"
    showText(mswkPRG1961, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1962 then
    mswkPRG1962 = "STWINFONT29/font000/I<430>"
    showText(mswkPRG1962, "STWINFONT29", "font000", "LEFT")
    mswkPRG1963 = "STWINFONT29/font001/I<431>"
    showText(mswkPRG1963, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1964 then
    mswkPRG1964 = "STWINFONT29/font000/I<432>"
    showText(mswkPRG1964, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1965 then
    mswkPRG1965 = "STWINFONT29/font000/I<385>"
    showText(mswkPRG1965, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1966 then
    mswkPRG1966 = "STWINFONT29/font001/I<433>"
    showText(mswkPRG1966, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1967 then
    mswkPRG1967 = "STWINFONT29/font000/I<434>"
    showText(mswkPRG1967, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 1968 then
    mswkPRG1968 = "STWINFONT29/font000/I<435>"
    showText(mswkPRG1968, "STWINFONT29", "font000", "LEFT")
    mswkPRG1969 = "STWINFONT29/font001/I<436>"
    showText(mswkPRG1969, "STWINFONT29", "font001", "LEFT")
elseif be:TXTgetCallNo() == 1970 then
    mswkPRG1970 = "STWINFONT29/font000/I<437>"
    showText(mswkPRG1970, "STWINFONT29", "font000", "LEFT")
-- 2000 to 2040: the Card Keeper (booster packs, album), which shares choices with the Digi-Lab. Most of its questions
-- and answers stand in the message window TALKFONT01.
elseif be:TXTgetCallNo() == 2000 then
    mswkPRG2000 = "STWINFONT12/font000/I<438>"
    showText(mswkPRG2000, "STWINFONT12", "font000", "LEFT")
elseif be:TXTgetCallNo() == 2001 then
    mswkPRG2001 = "STWINFONT34/font000/I<439>"
    showText(mswkPRG2001, "STWINFONT34", "font000", "LEFT")
    mswkPRG2002 = "STWINFONT34/font001/I<440>"
    showText(mswkPRG2002, "STWINFONT34", "font001", "LEFT")
elseif be:TXTgetCallNo() == 2003 then
    mswkPRG2003 = "TALKFONT01/font01/I<441>"
    showText(mswkPRG2003, "TALKFONT01", "font01", "LEFT")
    mswkPRG2004 = "TALKFONT01/font02/I<266>"
    showText(mswkPRG2004, "TALKFONT01", "font02", "LEFT")
elseif be:TXTgetCallNo() == 2005 then
    mswkPRG2005 = "TALKFONT01/font01/I<442>"
    showText(mswkPRG2005, "TALKFONT01", "font01", "LEFT")
    mswkPRG2006 = "TALKFONT01/font02/I<443>"
    showText(mswkPRG2006, "TALKFONT01", "font02", "LEFT")
elseif be:TXTgetCallNo() == 2007 then
    mswkPRG2007 = "TALKFONT01/font00/I<444>"
    showText(mswkPRG2007, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 2008 then
    mswkPRG2008 = "TALKFONT01/font01/I<445>"
    showText(mswkPRG2008, "TALKFONT01", "font01", "LEFT")
    mswkPRG2009 = "TALKFONT01/font02/I<443>"
    showText(mswkPRG2009, "TALKFONT01", "font02", "LEFT")
elseif be:TXTgetCallNo() == 2010 then
    mswkPRG2010 = "TALKFONT01/font00/I<446>"
    showText(mswkPRG2010, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 2011 then
    mswkPRG2011 = "TALKFONT01/font00/I<447>"
    showText(mswkPRG2011, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 2012 then
    mswkPRG2012 = "TALKFONT01/font00/I<448>"
    showText(mswkPRG2012, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 2013 then
    mswkPRG2013 = "TALKFONT01/font00/I<449>"
    showText(mswkPRG2013, "TALKFONT01", "font00", "LEFT")
elseif be:TXTgetCallNo() == 2020 then
    mswkPRG2020 = "STWINFONT29/font000/I<450>"
    showText(mswkPRG2020, "STWINFONT29", "font000", "LEFT")
elseif be:TXTgetCallNo() == 2021 then
    mswkPRG2021 = "STWINFONT29/font000/I<451>"
    showText(mswkPRG2021, "STWINFONT29", "font000", "LEFT")
-- A choice of four lines: the first digivolves, the last goes back to the Main Lobby. 2034 is the same without the
-- third line.
elseif be:TXTgetCallNo() == 2030 then
    mswkPRG2030 = "TALKFONT01/font01/I<307>"
    showText(mswkPRG2030, "TALKFONT01", "font01", "LEFT")
    mswkPRG2031 = "TALKFONT01/font02/I<452>"
    showText(mswkPRG2031, "TALKFONT01", "font02", "LEFT")
    mswkPRG2032 = "TALKFONT01/font03/I<441>"
    showText(mswkPRG2032, "TALKFONT01", "font03", "LEFT")
    mswkPRG2033 = "TALKFONT01/font04/I<266>"
    showText(mswkPRG2033, "TALKFONT01", "font04", "LEFT")
elseif be:TXTgetCallNo() == 2034 then
    mswkPRG2034 = "TALKFONT01/font01/I<307>"
    showText(mswkPRG2034, "TALKFONT01", "font01", "LEFT")
    mswkPRG2035 = "TALKFONT01/font02/I<452>"
    showText(mswkPRG2035, "TALKFONT01", "font02", "LEFT")
    mswkPRG2036 = "TALKFONT01/font03/I<266>"
    showText(mswkPRG2036, "TALKFONT01", "font03", "LEFT")
elseif be:TXTgetCallNo() == 2040 then
    mswkPRG2040 = "STWINFONT29/font000/I<453>"
    showText(mswkPRG2040, "STWINFONT29", "font000", "LEFT")
else
    -- No text belongs to this call number: a developers' warning, which shows nothing in the finished game.
    be:MsgBox("error textSet", be:TXTgetCallNo())
end

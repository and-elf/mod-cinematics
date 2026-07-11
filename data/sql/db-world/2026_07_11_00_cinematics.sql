-- mod-cinematics: the invisible flying "camera dolly" creature (entry 990200).
--
-- The operator's client viewpoint is bound to this creature (far-sight), so moving it IS moving
-- the camera. It uses an invisible model (11686, the standard Invisible Stalker) and the TRIGGER
-- extra-flag so it is non-interactive; the C++ adapter additionally makes it fly, hover, ignore
-- gravity and be immune. InhabitType 7 = ground|water|air lets it be positioned anywhere.

DELETE FROM `creature_template` WHERE `entry` = 990200;
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `type`, `InhabitType`, `RegenHealth`, `HealthModifier`, `DamageModifier`, `flags_extra`, `AIName`, `ScriptName`) VALUES
(990200, 'Camera Dolly', 'mod-cinematics', 1, 1, 35, 0, 1, 10, 7, 1, 1, 0, 128, '', '');

DELETE FROM `creature_template_model` WHERE `CreatureID` = 990200;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(990200, 0, 11686, 1, 1);

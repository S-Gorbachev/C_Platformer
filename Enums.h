#pragma once

enum class BonusType {
	None,
	Shield,
	Flight,
	SuperJump
};

enum class Condition {
	Jumping,
	Flying
};

enum class PlatformType {
	Normal,
	Bonus = 2,
	Deadly,
	Fake,
	Unstable,
	Moving
};

enum class MonsterType {
	Normal,
	Deadly,
	Shooter,
	Bonus
};
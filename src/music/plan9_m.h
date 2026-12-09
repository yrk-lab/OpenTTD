/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file plan9_m.h Base for the Plan 9 music driver. */

#ifndef MUSIC_PLAN9_H
#define MUSIC_PLAN9_H

#include "music_driver.hpp"

/** The Plan 9 music driver: MIDI played by 9front's games/dmid and games/opl3, mixed with the sound. */
class MusicDriver_Plan9 : public MusicDriver {
public:
	std::optional<std::string_view> Start(const StringList &param) override;
	void Stop() override;
	void PlaySong(const MusicSongInfo &song) override;
	void StopSong() override;
	bool IsSongPlaying() override;
	void SetVolume(uint8_t vol) override;
	std::string_view GetName() const override { return "plan9"; }
};

/** Factory for the Plan 9 music driver. */
class FMusicDriver_Plan9 : public DriverFactoryBase {
public:
	FMusicDriver_Plan9() : DriverFactoryBase(Driver::DT_MUSIC, 9, "plan9", "Plan 9 Music Driver") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<MusicDriver_Plan9>(); }
};

#endif /* MUSIC_PLAN9_H */

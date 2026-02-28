/*
OBS Bracket Plugin
Copyright (C) 2026 Arman <arman@example.com>

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program. If not, see <https://www.gnu.org/licenses/>
*/

#include <obs-module.h>
#include <string.h>

#include "bracket-source.h"
#include "plugin-support.h"

#define BRACKET_SOURCE_ID "obs_bracket_source"
#define BRACKET_TITLE_MAX 256

struct bracket_source {
	obs_source_t *source;
	uint32_t width;
	uint32_t height;
	int rounds;
	int players;
	char title[BRACKET_TITLE_MAX];
};

static const char *bracket_source_get_name(void *type_data)
{
	(void)type_data;
	return obs_module_text("BracketSource.Name");
}

static void bracket_source_update(void *data, obs_data_t *settings)
{
	struct bracket_source *bracket = data;
	const char *title = obs_data_get_string(settings, "title");

	bracket->width = (uint32_t)obs_data_get_int(settings, "width");
	bracket->height = (uint32_t)obs_data_get_int(settings, "height");
	bracket->rounds = (int)obs_data_get_int(settings, "rounds");
	bracket->players = (int)obs_data_get_int(settings, "players");

	if (!title) {
		title = "";
	}

	snprintf(bracket->title, sizeof(bracket->title), "%s", title);
}

static void *bracket_source_create(obs_data_t *settings, obs_source_t *source)
{
	struct bracket_source *bracket = bzalloc(sizeof(*bracket));

	bracket->source = source;
	bracket_source_update(bracket, settings);

	obs_log(LOG_INFO, "created bracket source instance");
	return bracket;
}

static void bracket_source_destroy(void *data)
{
	struct bracket_source *bracket = data;
	if (!bracket) {
		return;
	}

	obs_log(LOG_INFO, "destroyed bracket source instance");
	bfree(bracket);
}

static uint32_t bracket_source_get_width(void *data)
{
	struct bracket_source *bracket = data;
	return bracket ? bracket->width : 0;
}

static uint32_t bracket_source_get_height(void *data)
{
	struct bracket_source *bracket = data;
	return bracket ? bracket->height : 0;
}

static void bracket_source_render(void *data, gs_effect_t *effect)
{
	struct bracket_source *bracket = data;
	(void)effect;

	if (!bracket) {
		return;
	}

	/* Placeholder: rendering implementation will draw the bracket here. */
}

static void bracket_source_defaults(obs_data_t *settings)
{
	obs_data_set_default_string(settings, "title", "Tournament Bracket");
	obs_data_set_default_int(settings, "width", 1920);
	obs_data_set_default_int(settings, "height", 1080);
	obs_data_set_default_int(settings, "rounds", 4);
	obs_data_set_default_int(settings, "players", 8);
}

static obs_properties_t *bracket_source_properties(void *data)
{
	(void)data;

	obs_properties_t *props = obs_properties_create();

	obs_properties_add_text(props, "title", obs_module_text("BracketSource.Title"), OBS_TEXT_DEFAULT);
	obs_properties_add_int(props, "width", obs_module_text("BracketSource.Width"), 64, 7680, 1);
	obs_properties_add_int(props, "height", obs_module_text("BracketSource.Height"), 64, 4320, 1);
	obs_properties_add_int(props, "rounds", obs_module_text("BracketSource.Rounds"), 1, 16, 1);
	obs_properties_add_int(props, "players", obs_module_text("BracketSource.Players"), 2, 256, 1);

	return props;
}

static struct obs_source_info bracket_source_info = {
	.id = BRACKET_SOURCE_ID,
	.type = OBS_SOURCE_TYPE_INPUT,
	.output_flags = OBS_SOURCE_VIDEO | OBS_SOURCE_CUSTOM_DRAW,
	.get_name = bracket_source_get_name,
	.create = bracket_source_create,
	.destroy = bracket_source_destroy,
	.update = bracket_source_update,
	.get_width = bracket_source_get_width,
	.get_height = bracket_source_get_height,
	.video_render = bracket_source_render,
	.get_defaults = bracket_source_defaults,
	.get_properties = bracket_source_properties,
};

void register_bracket_source(void)
{
	obs_register_source(&bracket_source_info);
	obs_log(LOG_INFO, "registered source type '%s'", BRACKET_SOURCE_ID);
}

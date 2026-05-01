/*
OBS My Plugin
Copyright (C) 2026 You <you@example.com>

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

#include "my-plugin-source.h"
#include "plugin-support.h"

#define MY_PLUGIN_SOURCE_ID "obs_my_plugin_source"
#define MY_PLUGIN_TITLE_MAX 256

struct my_plugin_source {
	obs_source_t *source;
	uint32_t width;
	uint32_t height;
	int rounds;
	int players;
	char title[MY_PLUGIN_TITLE_MAX];
};

static const char *my_plugin_source_get_name(void *type_data)
{
	(void)type_data;
	return obs_module_text("MyPluginSource.Name");
}

static void my_plugin_source_update(void *data, obs_data_t *settings)
{
	struct my_plugin_source *my_plugin = data;
	const char *title = obs_data_get_string(settings, "title");

	my_plugin->width = (uint32_t)obs_data_get_int(settings, "width");
	my_plugin->height = (uint32_t)obs_data_get_int(settings, "height");
	my_plugin->rounds = (int)obs_data_get_int(settings, "rounds");
	my_plugin->players = (int)obs_data_get_int(settings, "players");

	if (!title) {
		title = "";
	}

	snprintf(my_plugin->title, sizeof(my_plugin->title), "%s", title);
}

static void *my_plugin_source_create(obs_data_t *settings, obs_source_t *source)
{
	struct my_plugin_source *my_plugin = bzalloc(sizeof(*my_plugin));

	my_plugin->source = source;
	my_plugin_source_update(my_plugin, settings);

	obs_log(LOG_INFO, "created my_plugin source instance");
	return my_plugin;
}

static void my_plugin_source_destroy(void *data)
{
	struct my_plugin_source *my_plugin = data;
	if (!my_plugin) {
		return;
	}

	obs_log(LOG_INFO, "destroyed my_plugin source instance");
	bfree(my_plugin);
}

static uint32_t my_plugin_source_get_width(void *data)
{
	struct my_plugin_source *my_plugin = data;
	return my_plugin ? my_plugin->width : 0;
}

static uint32_t my_plugin_source_get_height(void *data)
{
	struct my_plugin_source *my_plugin = data;
	return my_plugin ? my_plugin->height : 0;
}

static void my_plugin_source_render(void *data, gs_effect_t *effect)
{
	struct my_plugin_source *my_plugin = data;
	(void)effect;

	if (!my_plugin) {
		return;
	}

	/* Placeholder: rendering implementation will draw the my_plugin source here. */
}

static void my_plugin_source_defaults(obs_data_t *settings)
{
	obs_data_set_default_string(settings, "title", "My plugin name");
	obs_data_set_default_int(settings, "width", 1920);
	obs_data_set_default_int(settings, "height", 1080);
}

static obs_properties_t *my_plugin_source_properties(void *data)
{
	(void)data;

	obs_properties_t *props = obs_properties_create();

	obs_properties_add_text(props, "title", obs_module_text("MyPluginSource.Title"), OBS_TEXT_DEFAULT);
	obs_properties_add_int(props, "width", obs_module_text("MyPluginSource.Width"), 64, 7680, 1);
	obs_properties_add_int(props, "height", obs_module_text("MyPluginSource.Height"), 64, 4320, 1);

	return props;
}

static struct obs_source_info my_plugin_source_info = {
	.id = MY_PLUGIN_SOURCE_ID,
	.type = OBS_SOURCE_TYPE_INPUT,
	.output_flags = OBS_SOURCE_VIDEO | OBS_SOURCE_CUSTOM_DRAW,
	.get_name = my_plugin_source_get_name,
	.create = my_plugin_source_create,
	.destroy = my_plugin_source_destroy,
	.update = my_plugin_source_update,
	.get_width = my_plugin_source_get_width,
	.get_height = my_plugin_source_get_height,
	.video_render = my_plugin_source_render,
	.get_defaults = my_plugin_source_defaults,
	.get_properties = my_plugin_source_properties,
};

void register_my_plugin_source(void)
{
	obs_register_source(&my_plugin_source_info);
	obs_log(LOG_INFO, "registered source type '%s'", MY_PLUGIN_SOURCE_ID);
}

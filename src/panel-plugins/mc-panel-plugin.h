/** \file mc-panel-plugin.h
 *  \brief Standalone SDK header for MC panel plugins.
 *
 *  This is a self-contained version of the panel plugin API.
 *  It does not require any MC internal headers — only glib.
 */

#ifndef MC_PANEL_PLUGIN_SDK_H
#define MC_PANEL_PLUGIN_SDK_H

#include <glib.h>
#include <sys/types.h>
#include <sys/stat.h>

/*** align_crt_t (from lib/strutil.h) ***********************************************************/

typedef enum
{
    J_LEFT = 0x01,
    J_RIGHT = 0x02,
    J_CENTER = 0x03,
    J_CENTER_LEFT = 0x04,
    J_LEFT_FIT = 0x11,
    J_RIGHT_FIT = 0x12,
    J_CENTER_FIT = 0x13,
    J_CENTER_LEFT_FIT = 0x14
} align_crt_t;

/*** typedefs(not structures) and defined constants **********************************************/

#define MC_PANEL_PLUGIN_API_VERSION 4
#define MC_PANEL_PLUGIN_ENTRY       "mc_panel_plugin_register"

/*** enums ***************************************************************************************/

typedef enum
{
    MC_PPR_OK = 0,
    MC_PPR_FAILED = -1,
    MC_PPR_NOT_SUPPORTED = -2,
    MC_PPR_CLOSE = -3
} mc_pp_result_t;

typedef enum
{
    MC_PPF_NONE = 0,
    MC_PPF_NAVIGATE = 1 << 0,
    MC_PPF_GET_FILES = 1 << 1,
    MC_PPF_DELETE = 1 << 2,
    MC_PPF_CUSTOM_TITLE = 1 << 3,
    MC_PPF_CREATE = 1 << 4,
    MC_PPF_PUT_FILES = 1 << 5
} mc_pp_flags_t;

/*** structures declarations (and typedefs of structures)*****************************************/

typedef struct mc_panel_column_t
{
    const char *id;
    const char *title;
    int min_size;
    gboolean expands;
    align_crt_t default_just;
    gboolean use_in_user_format;
} mc_panel_column_t;

/* What mc provides to the plugin */
typedef struct mc_panel_host_t
{
    void (*refresh) (struct mc_panel_host_t *host);
    void (*set_hint) (struct mc_panel_host_t *host, const char *text);
    void (*message) (struct mc_panel_host_t *host, int flags, const char *title, const char *text);
    void (*run_command) (struct mc_panel_host_t *host, const char *command, int flags);
    gboolean (*open_diff) (struct mc_panel_host_t *host, const char *left_path,
                           const char *right_path);
    void (*close_plugin) (struct mc_panel_host_t *host, const char *dir_path);
    int (*get_marked_count) (struct mc_panel_host_t *host);
    const GString *(*get_next_marked) (struct mc_panel_host_t *host, int *current);
    const GString *(*get_current) (struct mc_panel_host_t *host);
    void *host_data;
} mc_panel_host_t;

/* What the plugin provides (callback table) */
typedef struct mc_panel_plugin_t
{
    int api_version;
    const char *name;
    const char *display_name;
    const char *proto;
    const char *prefix;
    mc_pp_flags_t flags;

    /* Required */
    void *(*open) (mc_panel_host_t *host, const char *open_path);
    void (*close) (void *plugin_data);
    mc_pp_result_t (*get_items) (void *plugin_data, void *list);

    /* Optional (NULL = not supported) */
    mc_pp_result_t (*chdir) (void *plugin_data, const char *path);
    mc_pp_result_t (*enter) (void *plugin_data, const char *fname, const struct stat *st);
    mc_pp_result_t (*view) (void *plugin_data, const char *fname, const struct stat *st,
                            gboolean plain_view);
    mc_pp_result_t (*get_help_info) (void *plugin_data, const char **filename, const char **node);
    mc_pp_result_t (*get_local_copy) (void *plugin_data, const char *fname, char **local_path);
    mc_pp_result_t (*put_file) (void *plugin_data, const char *local_path, const char *dest_name);
    mc_pp_result_t (*save_file) (void *plugin_data, const char *local_path,
                                 const char *remote_name);
    mc_pp_result_t (*delete_items) (void *plugin_data, const char **names, int count);
    const char *(*get_title) (void *plugin_data);
    mc_pp_result_t (*handle_key) (void *plugin_data, int key);
    mc_pp_result_t (*create_item) (void *plugin_data);
    const mc_panel_column_t *(*get_columns) (void *plugin_data, size_t *count);
    const char *(*get_column_value) (void *plugin_data, const char *fname, const char *column_id);
    const char *(*get_footer) (void *plugin_data);
    const char *(*get_focus_name) (void *plugin_data);
    const char *(*get_default_format) (void *plugin_data);
} mc_panel_plugin_t;

typedef const mc_panel_plugin_t *(*mc_panel_plugin_register_fn) (void);

/*** declarations of public functions ************************************************************/

/* Shared helper: build a struct stat and append one entry to the dir_list.
   Implemented in MC, resolved at dlopen time. */
extern void mc_pp_add_entry (void *list, const char *name, mode_t mode, off_t size, time_t mtime);

#endif /* MC_PANEL_PLUGIN_SDK_H */

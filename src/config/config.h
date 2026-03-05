#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    char *ext_name;
    char *out_name;
    char *root_dir;
    char *br_dir;
    char *br_ver;
    int fetch_mode;
} br2_config_t;

br2_config_t *config_create(void);
void config_destroy(br2_config_t *config);
int config_parse_args(br2_config_t *config, int argc, char **argv);
int config_resolve_paths(br2_config_t *config);
void config_print(const br2_config_t *config);

#endif /* CONFIG_H */

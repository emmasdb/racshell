
#include <argparse.hpp>
#include <string>
#include <iostream>
#include <memory>

#include "sear/sear.h"
#include "include/racshell/output_formatter.hpp"
#include "include/racshell/command_helper.hpp"
#include <nlohmann/json.hpp>
#include <stdlib.h>
#include <vector>

int main(int argc, char *argv[])
{
    argparse::ArgumentParser program("listuser");

    // Main parameter, the user to list
    program.add_argument("user")
        .help("RACF user to list");

    // Optional parameters for data not displayed by default
    racshell::add_toggle_argument(program, "-g", "--groups", "list connected RACF groups");
    racshell::add_toggle_argument(program, "-t", "--tso", "list TSO segment");
    racshell::add_toggle_argument(program, "-k", "--kerberos", "list kerberos segment");
    racshell::add_toggle_argument(program, "-c", "--cics", "list CICS segment");
    racshell::add_toggle_argument(program, "-O", "--omvs", "list OMVS segment");
    racshell::add_toggle_argument(program, "-x", "--csdata", "list CSDATA segment");
    program.add_argument("-a", "--all-segments")
        .help("list all profile segments")
        .default_value(false)
        .implicit_value(true)
        .nargs(0);
    racshell::add_output_options(program);
    racshell::add_toggle_argument(program, "-d", "--debug", "debug sear request and response");
    racshell::add_toggle_argument(program, "-j", "--json", "output as JSON");
    program.add_argument("--all-json")
        .help("output full raw SEAR JSON response")
        .default_value(false)
        .implicit_value(true)
        .nargs(0);

    try
    {
        program.parse_args(argc, argv);
    }
    catch (const std::exception &err)
    {
        racshell::print_error(std::cerr, err.what());
        std::cerr << program;
        return 1;
    }

    racshell::set_output_options(program);

    const std::string display_userid = program.get<std::string>("user");

    // Check if the input is too long to be a valid user
    if (display_userid.length() > 8)
    {
        racshell::print_error(std::cerr, "Invalid input, must be a valid RACF userid");
        return 1;
    }
    else
    {
        bool debug = program.get<bool>("debug");
        bool groups = program.get<bool>("groups");
        bool all_segments = program.get<bool>("all-segments");
        bool csdata = all_segments || program.get<bool>("csdata");
        bool tso = all_segments || program.get<bool>("tso");
        bool kerberos = all_segments || program.get<bool>("kerberos");
        bool cics = all_segments || program.get<bool>("cics");
        bool omvs = all_segments || program.get<bool>("omvs");
        bool json_output = program.get<bool>("json");
        bool all_json = program.get<bool>("all-json");
        
        const std::string request_userid = racshell::to_racf_identifier_text(display_userid);

        // extract user information
        nlohmann::json req = {
            {"operation", "extract"},
            {"admin_type", "user"},
            {"userid", request_userid}};

        std::string request_json = req.dump();
        sear_result_t *result = sear(request_json.c_str(), request_json.length(), debug);

        if (all_json)
        {
            std::cout << result->result_json << "\n";
            return 0;
        }

        racshell::SearResponseInfo sear_info = racshell::validate_sear_response(result->result_json, "user");
        if (!sear_info.success)
        {
            racshell::print_error(std::cerr, sear_info.error_message);
            return 1;
        }
        nlohmann::json base = sear_info.base;
        nlohmann::json profile = sear_info.profile;

        UserData user_data;
        user_data.userid = display_userid;
        racshell::assign_string(base, "base:name", user_data.name);
        racshell::assign_string(base, "base:installation_data", user_data.installation_data);
        racshell::assign_bool(base, "base:protected", user_data.protected_user);
        racshell::assign_bool(base, "base:restrict_global_access_checking", user_data.restrict_global_access_checking);
        racshell::assign_bool(base, "base:special", user_data.special);
        racshell::assign_bool(base, "base:operations", user_data.operations);
        racshell::assign_bool(base, "base:auditor", user_data.auditor);
        racshell::assign_bool(base, "base:read_only_auditor", user_data.read_only_auditor);
        racshell::assign_string(base, "base:owner", user_data.owner);
        racshell::assign_string(base, "base:default_group", user_data.default_group);
        racshell::assign_string(base, "base:create_date", user_data.created_date);
        racshell::assign_string(base, "base:last_access_date", user_data.last_access_date);
        racshell::assign_string(base, "base:last_access_time", user_data.last_access_time);
        racshell::assign_string(base, "base:revoke_date", user_data.revoke_date);
        racshell::assign_bool(base, "base:revoked", user_data.revoked);
        const auto contain = base.find("base:contain");
        if (contain != base.end() && contain->is_boolean())
        {
            user_data.contained = contain->get<bool>();
        }
        racshell::assign_bool(base, "base:password_expired", user_data.password_expired);
        racshell::assign_bool(base, "base:has_passphrase", user_data.has_passphrase);
        racshell::assign_bool(base, "base:has_password", user_data.has_password);
        racshell::assign_bool(base, "base:mfa_active", user_data.mfa_active);

        const auto passphrase_change_date = base.find("base:passphrase_change_date");
        if (passphrase_change_date != base.end() && passphrase_change_date->is_string())
        {
            user_data.passphrase_change_date = passphrase_change_date->get<std::string>();
        }
        const auto passphrase_change_interval = base.find("base:passphrase_change_interval");
        if (passphrase_change_interval != base.end() && passphrase_change_interval->is_number_integer())
        {
            user_data.passphrase_change_interval = passphrase_change_interval->get<int>();
        }
        const auto password_change_date = base.find("base:password_change_date");
        if (password_change_date != base.end() && password_change_date->is_string())
        {
            user_data.password_change_date = password_change_date->get<std::string>();
        }
        const auto password_change_interval = base.find("base:password_change_interval");
        if (password_change_interval != base.end() && password_change_interval->is_number_integer())
        {
            user_data.password_change_interval = password_change_interval->get<int>();
        }

        if (groups && base.contains("base:group_connections"))
        {
            for (const auto &group : base["base:group_connections"])
            {
                if (group.contains("base:group_connection_group"))
                {
                    user_data.groups.push_back(group["base:group_connection_group"]);
                }
            }
        }
        if (tso && profile.contains("tso"))
        {
            user_data.tso = profile["tso"];
        }
        if (omvs && profile.contains("omvs"))
        {
            user_data.omvs = profile["omvs"];
        }
        if (kerberos && profile.contains("kerberos"))
        {
            user_data.kerberos = profile["kerberos"];
        }
        if (cics && profile.contains("cics"))
        {
            user_data.cics = profile["cics"];
        }
        if (csdata && profile.contains("csdata") && profile["csdata"].is_object())
        {
            user_data.csdata = profile["csdata"];
        }

        std::unique_ptr<OutputFormatter> formatter;
        if (json_output)
        {
            formatter = std::make_unique<JsonFormatter>();
        }
        else
        {
            formatter = std::make_unique<TextFormatter>();
        }

        std::cout << formatter->format(user_data) << std::string("\n");
    }

    return 0;
}
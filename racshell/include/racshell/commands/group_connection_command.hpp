#pragma once

#include <argparse.hpp>
#include <nlohmann/json.hpp>

#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "sear/sear.h"
#include "include/racshell/command_helper.hpp"

namespace racshell
{

    struct GroupConnectionCommandSpec
    {
        const char *command_name;
        const char *operation;
        const char *userid_help;
        const char *group_help;
        const char *success_message; // e.g. "connected to" or "removed from"
        bool with_traits;
        const char *traits_help;     // ignored when with_traits is false
        std::function<void(argparse::ArgumentParser &)> setup_extra_args = nullptr;
        std::function<bool(const argparse::ArgumentParser &, std::string &)> validate_extra_args = nullptr;
        std::function<void(argparse::ArgumentParser &, nlohmann::json &)> apply_extra_args = nullptr;
    };

    inline int run_group_connection_command(int argc, char *argv[], const GroupConnectionCommandSpec &spec)
    {
        argparse::ArgumentParser program(spec.command_name);

        program.add_argument("userid")
            .help(spec.userid_help);

        program.add_argument("group")
            .help(spec.group_help);

        if (spec.with_traits)
        {
            program.add_argument("-t", "--traits")
                .help(spec.traits_help)
                .nargs(argparse::nargs_pattern::any);
        }

        if (spec.setup_extra_args)
        {
            spec.setup_extra_args(program);
        }

        add_output_options(program);
        add_toggle_argument(program, "-d", "--debug", "debug sear request and response");
        add_toggle_argument(program, "-j", "--json", "output as JSON");
        add_toggle_argument(program, "-a", "--all-json", "output full raw SEAR JSON response");

        try
        {
            program.parse_args(argc, argv);
        }
        catch (const std::exception &err)
        {
            print_error(std::cerr, err.what());
            std::cerr << program;
            return 1;
        }

        if (spec.validate_extra_args)
        {
            std::string validation_error;
            if (!spec.validate_extra_args(program, validation_error))
            {
                print_error(std::cerr, validation_error);
                return 1;
            }
        }

        set_output_options(program);

        const std::string userid = program.get<std::string>("userid");
        if (userid.length() > 8)
        {
            print_error(std::cerr, "Invalid input, must be a valid RACF userid");
            return 1;
        }

        const std::string group = program.get<std::string>("group");
        if (group.length() > 8)
        {
            print_error(std::cerr, "Invalid input, must be a valid RACF group");
            return 1;
        }

        const std::string request_userid = to_racf_identifier_text(userid);
        const std::string request_group = to_racf_identifier_text(group);

        const bool debug = program.get<bool>("debug");
        const bool json_output = program.get<bool>("json");
        const bool all_json = program.get<bool>("all-json");

        nlohmann::json request = {
            {"operation", spec.operation},
            {"admin_type", "group-connection"},
            {"userid", request_userid},
            {"group", request_group}};

        if (spec.with_traits)
        {
            nlohmann::json traits;
            if (!parse_traits(program.get<std::vector<std::string>>("traits"), traits))
            {
                return 1;
            }
            request["traits"] = traits;
        }

        if (spec.apply_extra_args)
        {
            spec.apply_extra_args(program, request);
        }

        const std::string request_json = request.dump();
        sear_result_t *result = sear(request_json.c_str(), request_json.length(), debug);

        if (all_json)
        {
            std::cout << result->result_json << "\n";
            return 0;
        }

        const SearOperationInfo op_info = validate_sear_operation_result(result->result_json);
        if (!op_info.success)
        {
            print_error(std::cerr, op_info.error_message);
            print_sear_errors(op_info.response, std::cerr);
            return 1;
        }

        if (json_output)
        {
            nlohmann::json output;
            output["userid"] = userid;
            output["group"] = group;
            output["status"] = spec.success_message;
            std::cout << output.dump(2) << "\n";
        }
        else
        {
            print_operation_success(std::cout,
                                    "User " + userid + " " + spec.success_message + " group " + group + " successfully.");
        }
        return 0;
    }

} // namespace racshell

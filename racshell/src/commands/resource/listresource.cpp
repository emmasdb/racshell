#include <argparse.hpp>
#include <array>
#include <string>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

#include "sear/sear.h"
#include "include/racshell/output_formatter.hpp"
#include "include/racshell/command_helper.hpp"
#include "include/racshell/data/resource_data.hpp"
#include <nlohmann/json.hpp>

int main(int argc, char *argv[])
{
    argparse::ArgumentParser program("listresource");

    program.add_argument("resource")
        .help("resource profile name, e.g. IRR.RADMIN.**");

    program.add_argument("class")
        .help("resource profile class, e.g. facility");

    const std::array<std::pair<const char *, const char *>, 17> resource_segments = {{
        {"cdtinfo", "CDTINFO"},
        {"cfdef", "CFDEF"},
        {"dlfdata", "DLFDATA"},
        {"eim", "EIM"},
        {"kerb", "KERB"},
        {"icsf", "ICSF"},
        {"ictx", "ICTX"},
        {"idtparms", "IDTPARMS"},
        {"jes", "JES"},
        {"mfpolicy", "MFPOLICY"},
        {"proxy", "PROXY"},
        {"session", "SESSION"},
        {"sigver", "SIGVER"},
        {"ssignon", "SSIGNON"},
        {"stdata", "STDATA"},
        {"svfmr", "SVFMR"},
        {"tme", "TME"},
    }};

    // Optional parameters for data not displayed by default
    racshell::add_toggle_argument(program, "-x", "--csdata", "list CSDATA segment");
    for (const auto &[segment_name, segment_label] : resource_segments)
    {
        const std::string long_name = "--" + std::string(segment_name);
        const std::string help_text = "list " + std::string(segment_label) + " segment";
        racshell::add_toggle_argument(program, long_name.c_str(), help_text.c_str());
    }
    racshell::add_toggle_argument(program, "-l", "--access", "list access control list");
    racshell::add_toggle_argument(program, "-a", "--all-segments", "list all profile segments");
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

    const std::string display_resource = program.get<std::string>("resource");
    if (display_resource.empty() || display_resource.length() > 44)
    {
        racshell::print_error(std::cerr, "Invalid input, resource profile name must not exceed 44 characters");
        return 1;
    }

    const std::string display_resource_class = program.get<std::string>("class");
    if (display_resource_class.empty() || display_resource_class.length() > 8)
    {
        racshell::print_error(std::cerr, "Invalid input, resource profile class must not exceed 8 characters");
        return 1;
    }

    const std::string request_resource = racshell::to_racf_identifier_text(display_resource);
    const std::string request_resource_class = racshell::to_racf_resource_class_text(display_resource_class);

    const bool debug = program.get<bool>("debug");
    const bool json_output = program.get<bool>("json");
    const bool all_json = program.get<bool>("all-json");
    const bool all_segments = program.get<bool>("all-segments");
    const bool csdata = all_segments || program.get<bool>("csdata");
    const bool access = program.get<bool>("access");
    std::vector<std::string> requested_segments;
    for (const auto &segment_option : resource_segments)
    {
        if (program.get<bool>(segment_option.first))
        {
            requested_segments.emplace_back(segment_option.first);
        }
    }

    nlohmann::json request = {
        {"operation", "extract"},
        {"admin_type", "resource"},
        {"resource", request_resource},
        {"class", request_resource_class}};

    const std::string request_json = request.dump();
    sear_result_t *result = sear(request_json.c_str(), request_json.length(), debug);

    if (all_json)
    {
        std::cout << result->result_json << "\n";
        return 0;
    }

    const racshell::SearResponseInfo sear_info = racshell::validate_sear_response(result->result_json, "resource");
    if (!sear_info.success)
    {
        racshell::print_error(std::cerr, sear_info.error_message);
        return 1;
    }

    ResourceData resource_data;
    resource_data.resource = display_resource;
    resource_data.resource_class = display_resource_class;
    resource_data.all_segments = all_segments;
    resource_data.requested_segments = std::move(requested_segments);
    resource_data.base = sear_info.base;
    resource_data.profile = sear_info.profile;
    racshell::assign_string(sear_info.base, "base:owner", resource_data.owner);
    resource_data.owner = racshell::from_racf_identifier_text(resource_data.owner);
    racshell::assign_string(sear_info.base, "base:universal_access", resource_data.uacc);
    
    if (csdata && sear_info.profile.contains("csdata") && sear_info.profile["csdata"].is_object())
    {
        resource_data.csdata = sear_info.profile["csdata"];
    }

    if (access && sear_info.base.contains("base:access_list") && sear_info.base["base:access_list"].is_array())
    {
        for (const auto &entry : sear_info.base["base:access_list"])
        {
            AccessEntry access_entry;
            if (entry.contains("base:access_type") && entry["base:access_type"].is_string())
            {
                access_entry.access_type = entry["base:access_type"].get<std::string>();
            }
            if (entry.contains("base:access_id") && entry["base:access_id"].is_string())
            {
                access_entry.access_id = racshell::from_racf_identifier_text(entry["base:access_id"].get<std::string>());
            }
            resource_data.access_list.push_back(access_entry);
        }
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

    std::cout << formatter->format(resource_data) << "\n";
    return 0;
}

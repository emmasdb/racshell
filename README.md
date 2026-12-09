
![C++ Version](https://img.shields.io/badge/https%3A%2F%2Fimg.shields.io%2Fbadge%2Fany_text-C%2B%2B20-blue?label=C%2B%2B20%20Version)
![z/OS Version](https://img.shields.io/badge/https%3A%2F%2Fimg.shields.io%2Fbadge%2Fany_text-z%2FOS%203.1%2B-blue?label=OS)

![RACSHELL Logo](https://github.com/Mainframe-Renewal-Project/racshell/blob/main/logo.png)

# RACSHELL

Open source RACF shell interface intended for z/OS Unix SSH sessions. Built with SEAR and C++20.

## Permissions

To use RACSHELL you will need access to one or more of the RACF profiles documented in the [SEAR documentation](https://mainframe-renewal-project.github.io/sear-docs/authorizations/), depending on the commands you intend to execute. You will also need access to group special, system special, read-only auditor, or FIELD class profiles in addition to the IRRSEQ00, IRRSDL64, and IRRSMO00 API accesses. Whether you can make do with something like group/system special or group/system auditor depends on whether or not you need to change or list things in RACF.

## Commands

The following commands are currently implemented in `racshell/`.

### Command Overview

| Command | Category | Purpose | Key Options |
| --- | --- | --- | --- |
| `adduser` | User | Create RACF user | `--traits`, `--name`, `--special`, `--read-only-auditor`, `--auditor`, `--operations`, `--never-contain`, `--restricted`, `--default-group`, `--owner`, `--omvs-uid`, `--omvs-home-dir`, `--shell`, `--installation-data`, `--account-number`, `--default-command`, `--logon-procedure`, `--region-size`, `--password`, `--phrase`, `--omvs-auto-uid`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `altuser` | User | Alter RACF user | `--traits`, `--name`, `--special`, `--read-only-auditor`, `--auditor`, `--operations`, `--never-contain`, `--restricted`, `--default-group`, `--owner`, `--omvs-uid`, `--omvs-home-dir`, `--shell`, `--installation-data`, `--account-number`, `--default-command`, `--logon-procedure`, `--region-size`, `--omvs-auto-uid`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `deleteuser` | User | Delete RACF user | `--json`, `--debug`, `--all-json`, `--no-color` |
| `listuser` | User | Display RACF user details | `--groups`, `--tso`, `--kerberos`, `--cics`, `-O, --omvs`, `--csdata`, `-a, --all-segments`, `--json`, `--all-json`, `--debug`, `--no-color` |
| `searchusers` | User | Search RACF users | `--filter`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `compareusers` | User | Compare two RACF users | `--groups`, `--security`, `--tso`, `--kerberos`, `--cics`, `-O, --omvs`, `--csdata`, `--json`, `--all-json`, `--debug`, `--no-color` |
| `resume` | User | Resume a RACF user | `--json`, `--debug`, `--all-json`, `--no-color` |
| `revoke` | User | Revoke a RACF user | `--json`, `--debug`, `--all-json`, `--no-color` |
| `contain` | User | Contain a RACF user | `--json`, `--debug`, `--all-json`, `--no-color` |
| `resetpassword` | User | Reset RACF user password | `--json`, `--debug`, `--all-json`, `--no-color` |
| `resetphrase` | User | Reset RACF user passphrase | `--json`, `--debug`, `--all-json`, `--no-color` |
| `addgroup` | Group | Create RACF group | `--traits`, `--superior-group`, `--owner`, `--dataset-model`, `--installation-data`, `--omvs-gid`, `--omvs-auto-gid`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `altgroup` | Group | Alter RACF group | `--traits`, `--superior-group`, `--owner`, `--dataset-model`, `--installation-data`, `--omvs-gid`, `--omvs-auto-gid`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `deletegroup` | Group | Delete RACF group | `--json`, `--debug`, `--all-json`, `--no-color` |
| `connect` | Group | Connect user to RACF group | `--traits`, `--owner`, `--special`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `remove` | Group | Remove user from RACF group | `--json`, `--debug`, `--all-json`, `--no-color` |
| `listgroup` | Group | Display RACF group details | `--users`, `-O, --omvs`, `--csdata`, `--dfp`, `-t, --tme`, `--ovm`, `-a, --all-segments`, `--json`, `--all-json`, `--debug`, `--no-color` |
| `searchgroups` | Group | Search RACF groups | `--filter`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `comparegroups` | Group | Compare two RACF groups | `--users`, `-O, --omvs`, `--csdata`, `--json`, `--all-json`, `--debug`, `--no-color` |
| `racfchart` | Chart | Draw group or user hierarchies | `group`, `user`, `--levels`, `--width`, `--vertical`, `-O, --omvs`, `--users`, `--no-utf8`, `--json`, `--debug`, `--no-color` |
| `adddataset` | Dataset | Create RACF dataset profile | `--generic`, `--traits`, `--installation-data`, `--dataset-model`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `altdataset` | Dataset | Alter RACF dataset profile | `--traits`, `--installation-data`, `--dataset-model`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `deletedataset` | Dataset | Delete RACF dataset profile | `--generic`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `listdataset` | Dataset | Display RACF dataset profile details | `--generic`, `--csdata`, `--dfp`, `--tme`, `--access`, `-a, --all-segments`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `searchdatasets` | Dataset | Search RACF dataset profiles | `--filter`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `addresource` | Resource | Create RACF resource profile | `--traits`, `--installation-data`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `altresource` | Resource | Alter RACF resource profile | `--traits`, `--installation-data`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `deleteresource` | Resource | Delete RACF resource profile | `--json`, `--debug`, `--all-json`, `--no-color` |
| `listresource` | Resource | Display RACF resource profile details | `--csdata`, `--cdtinfo`, `--cfdef`, `--dlfdata`, `--eim`, `--kerb`, `--icsf`, `--ictx`, `--idtparms`, `--jes`, `--mfpolicy`, `--proxy`, `--session`, `--sigver`, `--ssignon`, `--stdata`, `--svfmr`, `--tme`, `--access`, `-a, --all-segments`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `searchresource` | Resource | Search RACF resource profiles by class | `--filter`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `permitdataset` | Permit | Grant access to dataset profile | `--generic`, `--volume` (max 8 chars), `--traits`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `permitresource` | Permit | Grant access to resource profile | `--traits`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `deletepermitdataset` | Permit | Revoke access to dataset profile | `--generic`, `--volume` (max 8 chars), `--json`, `--debug`, `--all-json`, `--no-color` |
| `deletepermitresource` | Permit | Revoke access to resource profile | `--json`, `--debug`, `--all-json`, `--no-color` |
| `addkeyring` | Keyring | Create a RACF keyring | `--json`, `--debug`, `--all-json`, `--no-color` |
| `deletekeyring` | Keyring | Delete a RACF keyring | `--json`, `--debug`, `--all-json`, `--no-color` |
| `listkeyring` | Keyring | Display keyring and certificate details | `--json`, `--debug`, `--all-json`, `--no-color` |
| `racfctl` | System | Display or alter RACF system options (SETROPTS) | `list`, `modify`, `refresh`, `--json`, `--debug`, `--all-json`, `--no-color` |
| `rrsflist` | RRSF | Display RRSF configuration and nodes (read-only) | `--nodes`, `--settings`, `--json`, `--debug`, `--all-json`, `--no-color` |

All commands accept `-n`, `--no-color`, or `--no-colour` to disable coloured output. Use `--no-utf8` or `--no-utf-8` for ASCII line and status symbols in terminals without UTF-8 support.
All commands also provide `-h, --help` and `-v, --version`.
RACF user IDs and group IDs must not exceed 8 characters.

## System Options

### racfctl

Display or alter RACF system options from z/OS Unix, using SEAR's `racf-options` interface rather than invoking TSO SETROPTS.

Usage:

`racfctl list [options]`

`racfctl modify [<trait> ...] [options]`

`racfctl refresh <class> [--generic] [options]`

`list` displays system settings in grouped, coloured sections. Class lists are hidden by default. `modify` requires at least one system option flag or positional `key=value` trait and performs an alter request. Flags and positional traits can be combined, but the same trait cannot be supplied in both forms. Positional values are parsed as booleans, integers, or strings; flags preserve the data types expected by SEAR.

List detail flags (`list` only, can be combined):

- `-c, --classes` display all class lists
- `--active-classes` display active classes
- `--raclist` display RACLIST classes
- `--generic` display generic profile checking classes
- `--genlist` display generic profile sharing classes
- `--generic-command-classes` display generic command classes
- `--audit-classes` display profile change auditing classes
- `--statistics-classes` display statistics classes
- `--global-access-classes` display global access classes
- `--logging-classes` display audit logging class lists

These selectors also apply to `--json`. Use `--all-json` for the unfiltered SEAR response, including all class lists.

`refresh` requires one class name and refreshes RACLIST profiles by default. `-g, --generic` selects GENERIC profiles instead. Class names are normalized to uppercase. A bare `racfctl refresh` is rejected; there is no automatic all-class refresh. Refreshing is a separate subcommand, not a `modify --refresh` flag.

Common system option flags (`modify` only):

| Flag | Value | Purpose |
| --- | --- | --- |
| `--classact`, `--noclassact` | classes | Activate or deactivate classes |
| `--raclist`, `--noraclist` | classes | Enable or disable RACLIST processing |
| `--generic` | classes | Enable generic profile checking |
| `--genlist`, `--nogenlist` | classes | Enable or disable generic profile sharing |
| `--audit`, `--noaudit` | classes | Enable or disable profile change auditing |
| `--password-interval` | interval | Maximum password change interval |
| `--min-password-interval` | interval | Minimum password change interval |
| `--passphrase-interval` | interval | Passphrase change interval |
| `--password-warning` | interval | Password expiration warning interval |
| `--inactive-interval` | interval | Inactive userid revocation interval |
| `--password-history` | unsigned integer | Previous passwords to remember |
| `--max-password-attempts` | unsigned integer | Incorrect password attempts before revocation |
| `--mixed-case-passwords` | `true` or `false` | Mixed-case password support |
| `--special-character-passwords` | `true` or `false` | Special password character support |
| `--program-control` | `true` or `false` | Program control |
| `--special-user-audit` | `true` or `false` | Audit commands issued by SPECIAL users |
| `--operator-audit` | `true` or `false` | Audit operator actions |
| `--group-list` | `true` or `false` | List-of-groups access checking |
| `--initstat` | `true` or `false` | User verification statistics |

Quote space-separated class names when specifying multiple classes, for example `--classact 'FACILITY XFACILIT'`. Interval flags are passed as SEAR strings; integer flags reject negative or nonnumeric values.

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output the extracted profile or operation status as JSON
- `-a, --all-json` output full raw SEAR JSON response; failed requests still return a nonzero exit status

Examples:

```sh
racfctl list
racfctl list --active-classes
racfctl list --raclist --generic
racfctl list --classes
racfctl list --json
racfctl modify --max-password-attempts 5 --password-history 10
racfctl refresh appl
racfctl refresh --generic DATASET
racfctl modify --mixed-case-passwords true --special-user-audit false
racfctl modify --classact 'FACILITY XFACILIT' base:program_control=true
```

Warning: changes affect the whole system. Review planned changes before executing them, and protect extracted settings and debug output as sensitive information.

See SEAR's [system options examples](https://mainframe-renewal-project.github.io/sear-docs/python/setropts/) and [supported RACF options traits](https://mainframe-renewal-project.github.io/sear-docs/traits/racf_options/) for the full set of available settings, including RACLIST refresh traits.

## RRSF

### rrsflist

Display the RRSF configuration using SEAR's `racf-rrsf` extract interface. This command is read-only; SEAR does not support adding, modifying, deleting, or searching RRSF configuration.

Usage:

`rrsflist [options]`

By default, the command shows subsystem and direction settings with a compact overview of each node. Detailed workspace, network, and notification information is optional.

Options:

- `-N, --nodes` display full node details
- `-s, --settings` display notification destinations and output settings
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output the selected configuration details as JSON
- `-a, --all-json` output the unfiltered raw SEAR JSON response; failed requests still return a nonzero exit status

Examples:

```sh
rrsflist
rrsflist --nodes --settings
rrsflist --json
rrsflist --all-json
```

RRSF data and debug output contain sensitive system-layout and network information. Store them securely. See SEAR's [RRSF documentation](https://mainframe-renewal-project.github.io/sear-docs/python/rrsf/) for details and required API support.

## User Commands

User administration and lookup commands.

### adduser

Create a RACF user.

Usage:

`adduser <userid> [options]`

Options:

- `-t, --traits` traits to set (repeatable), e.g. `base:name='John Doe' omvs:uid=24`
- `--name <name>` full name of the user (maximum 20 characters)
- `--special` grant the user system SPECIAL authority
- `--read-only-auditor` grant the user read only auditor
- `--auditor` grant the user AUDITOR authority
- `--operations` grant the user OPERATIONS authority
- `--never-contain` prevent the user from being contained
- `--restricted` restrict global access checking for the user
- `-g, --default-group <group>` default RACF group for the user (maximum 8 characters)
- `-o, --owner <userid>` owner of the user (maximum 8 characters)
- `--omvs-uid <uid>` z/OS Unix user ID (UID) for the user
- `--omvs-home-dir <directory>` z/OS Unix home directory for the user (maximum 32 characters)
- `--shell <path>` z/OS Unix default shell for the user (maximum 32 characters)
- `--installation-data <text>` installation data for the user (maximum 255 characters)
- `--account-number <value>` TSO account number for the user
- `--default-command <command>` default TSO command for the user
- `--logon-procedure <procedure>` TSO logon procedure for the user (maximum 8 characters)
- `--region-size <size>` default TSO region size (maximum 8 digits)
- `--password <password>` initial password for the user
- `--phrase <passphrase>` initial passphrase for the user (maximum 100 characters)
- `-G, --omvs-auto-uid` automatically assign a z/OS Unix UID to the user
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### altuser

Alter an existing RACF user.

Usage:

`altuser <userid> [options]`

Options:

- `-t, --traits` traits to alter (repeatable), e.g. `base:name='LEONARD CARCARAMO' base:special=true`
- `--name <name>` full name of the user (maximum 20 characters)
- `-s, --special <true|false>` set the user SPECIAL attribute
- `--read-only-auditor` grant the user READONLY authority
- `--auditor` grant the user AUDITOR authority
- `--operations` grant the user OPERATIONS authority
- `--never-contain` prevent the user from being contained
- `--restricted` restrict global access checking for the user
- `-g, --default-group <group>` default RACF group for the user (maximum 8 characters)
- `-o, --owner <userid>` owner of the user (maximum 8 characters)
- `--omvs-uid <uid>` z/OS Unix user ID (UID) for the user
- `--omvs-home-dir <directory>` z/OS Unix home directory for the user (maximum 32 characters)
- `--shell <path>` z/OS Unix default shell for the user (maximum 32 characters)
- `--installation-data <text>` installation data for the user (maximum 255 characters)
- `--account-number <value>` TSO account number for the user
- `--default-command <command>` default TSO command for the user
- `--logon-procedure <procedure>` TSO logon procedure for the user (maximum 8 characters)
- `--region-size <size>` default TSO region size (maximum 8 digits)
- `-G, --omvs-auto-uid` automatically assign a z/OS Unix UID to the user
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### deleteuser

Delete a RACF user.

Usage:

`deleteuser <userid> [options]`

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### listuser

Extract and display RACF user details.

Usage:

`listuser <user> [options]`

Options:

- `-g, --groups` list connected RACF groups
- `-t, --tso` list TSO segment
- `-k, --kerberos` list Kerberos segment
- `-c, --cics` list CICS segment
- `-O, --omvs` list OMVS segment
- `-x, --csdata` list CSDATA segment
- `-a, --all-segments` list all profile segments
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `--all-json` output full raw SEAR JSON response

### searchusers

Search for RACF users.

Usage:

`searchusers [options]`

Options:

- `-f, --filter` filter users by userid pattern (optional), e.g. `IBM`
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### compareusers

Compare two RACF users and report any differences in their extracted data.

Usage:

`compareusers <left-user> <right-user> [options]`

Options:

- `-g, --groups` compare connected groups
- `-s, --security` compare security data
- `-t, --tso` compare TSO segment
- `-k, --kerberos` compare Kerberos segment
- `-c, --cics` compare CICS segment
- `-O, --omvs` compare OMVS segment
- `-x, --csdata` compare CSDATA segment
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output differences as JSON
- `-a, --all-json` output full raw SEAR JSON responses

### resume

Resume a RACF user.

Usage:

`resume <userid> [options]`

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### revoke

Revoke a RACF user.

Usage:

`revoke <userid> [options]`

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### contain

Contain a RACF user by setting the SEAR trait `base:contain` to `true`. This is separate from revocation and requires z/OS 3.2 or later.

Usage:

`contain <userid> [options]`

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### resetpassword

Reset a RACF user's password.

Usage:

`resetpassword <userid> <password> [options]`

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### resetphrase

Reset a RACF user's passphrase.

Usage:

`resetphrase <userid> <passphrase> [options]`

Options:

- Passphrase must not exceed 100 characters
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

NOTE: this is not tested, and is lacking of NOPASSWORD to ensure the password is not kept

### Group Commands

Group administration and lookup commands.

### addgroup

Create a RACF group.

Usage:

`addgroup <group> [options]`

Options:

- `-t, --traits` traits to set (repeatable), e.g. `base:owner=SYS1 base:superior_group=SYS1`
- `-s, --superior-group <group>` superior group for the new group
- `-o, --owner <userid>` owner of the new group
- `--dataset-model` mark the group as a dataset model profile
- `--installation-data <text>` installation data for the new group (maximum 255 characters)
- `-g, --omvs-gid <gid>` z/OS Unix group ID (GID) for the new group
- `-G, --omvs-auto-gid` automatically assign a z/OS Unix GID to the new group
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### altgroup

Alter an existing RACF group.

Usage:

`altgroup <group> [options]`

Options:

- `-t, --traits` traits to alter (repeatable), e.g. `base:owner=SYS1 omvs:gid=1234567`
- `-s, --superior-group <group>` superior group for the group
- `-o, --owner <userid>` owner of the group
- `--dataset-model` mark the group as a dataset model profile
- `--installation-data <text>` installation data for the group (maximum 255 characters)
- `-g, --omvs-gid <gid>` z/OS Unix group ID (GID) for the group
- `-G, --omvs-auto-gid` automatically assign a z/OS Unix GID to the group
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### deletegroup

Delete a RACF group.

Usage:

`deletegroup <group> [options]`

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### listgroup

Extract and display RACF group details.

Usage:

`listgroup <group> [options]`

Options:

- `-u, --users` list connected users
- `-O, --omvs` list OMVS segment
- `-x, --csdata` list CSDATA segment
- `--dfp` list DFP segment
- `-t, --tme` list TME segment
- `--ovm` list OVM segment
- `-a, --all-segments` list all profile segments
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `--all-json` output full raw SEAR JSON response

### searchgroups

Search for RACF groups.

Usage:

`searchgroups [options]`

Options:

- `-f, --filter` filter groups by name pattern (optional), e.g. `SYS`
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### comparegroups

Compare two RACF groups and report any differences in their extracted data.

Usage:

`comparegroups <left-group> <right-group> [options]`

Options:

- `-u, --users` compare connected users
- `-O, --omvs` compare OMVS segment
- `-x, --csdata` compare CSDATA segment
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output differences as JSON
- `-a, --all-json` output full raw SEAR JSON responses

### racfchart

Draw a RACF group hierarchy or a user's connected groups and their subgroups.

Usage:

`racfchart group [root] [options]`

`racfchart user <userid> [options]`

Options:

- `-l, --levels` maximum levels below the group root or connected groups (0 for unlimited)
- `-w, --width` maximum chart width before switching to vertical layout (0 for terminal width)
- `-v, --vertical` stack subgroups vertically
- `-O, --omvs` show OMVS segment presence and GID for each group
- `-u, --users` show connected user count for each group, capped at `100+`
- `--no-utf8`, `--no-utf-8` use ASCII line and status symbols for terminal compatibility
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output the chart as JSON

With `--omvs` and `--users`, each requested detail appears on its own line below the group name. The OMVS line shows `no OMVS` or `OMVS GID=<gid>` (`?` if the GID is unavailable); the user line shows `users=N` or `users=100+`. JSON nodes include an `omvs` boolean and a `gid` number or `null` when `--omvs` is enabled, and `user_count` as a number or `100+` when `--users` is enabled.

### connect

Connect a RACF user to a RACF group.

Usage:

`connect <userid> <group> [options]`

Options:

- `-t, --traits` connection traits to set (repeatable), e.g. `base:special=true`
- `-o, --owner <userid>` set the owner of the group connection
- `-s, --special` grant group-special authority to the user
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### remove

Remove a RACF user from a RACF group.

Usage:

`remove <userid> <group> [options]`

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

## Dataset Commands

Dataset profile administration commands.

### adddataset

Create a RACF dataset profile.

Usage:

`adddataset <dataset> [options]`

Options:

- `-t, --traits` traits to set (repeatable), e.g. `base:universal_access=None base:owner=eswift`
- `--installation-data <text>` installation data for the dataset profile (maximum 255 characters)
- `--dataset-model` mark the dataset profile as a model profile
- `-g, --generic` treat the dataset name as a generic profile (e.g. `ESWIFT.TEST.**`)
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### altdataset

Alter a RACF dataset profile.

Usage:

`altdataset <dataset> [options]`

Options:

- `-t, --traits` traits to alter (repeatable), e.g. `base:universal_access=None base:owner=eswift`
- `--installation-data <text>` installation data for the dataset profile (maximum 255 characters)
- `--dataset-model` mark the dataset profile as a model profile
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### deletedataset

Delete a RACF dataset profile.

Usage:

`deletedataset <dataset> [options]`

Options:

- `-g, --generic` treat the dataset name as a generic profile
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### listdataset

Extract and display RACF dataset profile details.

Usage:

`listdataset <dataset> [options]`

Options:

- `-g, --generic` treat the dataset name as a generic profile
- `-x, --csdata` list CSDATA segment
- `--dfp` list DFP segment
- `--tme` list TME segment
- `-l, --access` list access control list
- `-a, --all-segments` list all profile segments
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `--all-json` output full raw SEAR JSON response

### searchdatasets

Search for RACF dataset profiles.

Usage:

`searchdatasets [options]`

Options:

- `-f, --filter` filter dataset profiles by name pattern (optional), e.g. `LEONARD`
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

## Resource Commands

Resource profile administration and lookup commands.

### addresource

Create a RACF resource profile.

Usage:

`addresource <resource> <class> [options]`

Options:

- `-t, --traits` traits to set (repeatable), e.g. `base:owner=SECADM base:universal_access=None`
- `--installation-data <text>` installation data for the resource profile (maximum 255 characters)
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### altresource

Alter an existing RACF resource profile.

Usage:

`altresource <resource> <class> [options]`

Options:

- `-t, --traits` traits to alter (repeatable), e.g. `base:owner=SECADM base:universal_access=None`
- `--installation-data <text>` installation data for the resource profile (maximum 255 characters)
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### deleteresource

Delete a RACF resource profile.

Usage:

`deleteresource <resource> <class> [options]`

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### listresource

Extract and display RACF resource profile details.

Usage:

`listresource <resource> <class> [options]`

Options:

- `-x, --csdata` list CSDATA segment
- `--cdtinfo` list CDTINFO segment
- `--cfdef` list CFDEF segment
- `--dlfdata` list DLFDATA segment
- `--eim` list EIM segment
- `--kerb` list KERB segment
- `--icsf` list ICSF segment
- `--ictx` list ICTX segment
- `--idtparms` list IDTPARMS segment
- `--jes` list JES segment
- `--mfpolicy` list MFPOLICY segment
- `--proxy` list PROXY segment
- `--session` list SESSION segment
- `--sigver` list SIGVER segment
- `--ssignon` list SSIGNON segment
- `--stdata` list STDATA segment
- `--svfmr` list SVFMR segment
- `--tme` list TME segment
- `-l, --access` list access control list
- `-a, --all-segments` list all profile segments
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `--all-json` output full raw SEAR JSON response

### searchresource

Search for RACF resource profiles in a given class.

Usage:

`searchresource <class> [options]`

Options:

- `-f, --filter` filter resource profiles by name pattern (optional), e.g. `IRR`
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

## Permit Commands

Permit (access control list) administration and management commands.

### permitdataset

Grant a user access to a RACF dataset profile.

Usage:

`permitdataset <dataset> [--volume <volume>] <userid> [options]`

Options:

- `-g, --generic` treat the dataset name as a generic profile (e.g. `ESWIFT.TEST.**`)
- `--volume <volume>` volume name for the dataset (maximum 8 characters)
- `-t, --traits` permit traits (repeatable), e.g. `base:access=READ`
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### permitresource

Grant a user access to a RACF resource profile.

Usage:

`permitresource <resource> <class> <userid> [options]`

Options:

- `-t, --traits` permit traits (repeatable), e.g. `base:access=READ`
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### deletepermitdataset

Revoke a user's access to a RACF dataset profile.

Usage:

`deletepermitdataset <dataset> [--volume <volume>] <userid> [options]`

Options:

- `-g, --generic` treat the dataset name as a generic profile
- `--volume <volume>` volume name for the dataset (maximum 8 characters)
- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

### deletepermitresource

Revoke a user's access to a RACF resource profile.

Usage:

`deletepermitresource <resource> <class> <userid> [options]`

Options:

- `-n, --no-color` disable coloured output
- `-d, --debug` debug SEAR request and response
- `-j, --json` output as JSON
- `-a, --all-json` output full raw SEAR JSON response

## Keyring Commands

Keyring administration and lookup commands. Each command requires both the keyring name and owner userid.

### addkeyring

Create a RACF keyring.

Usage:

`addkeyring <owner> <keyring> [options]`

### deletekeyring

Delete a RACF keyring.

Usage:

`deletekeyring <owner> <keyring> [options]`

### listkeyring

Extract keyring details, including associated certificates.

Usage:

`listkeyring <owner> <keyring> [options]`

All keyring commands support `-n, --no-color`, `-d, --debug`, `-j, --json`, and `-a, --all-json`.

## Build pre-reqs

To compile RACSHELL you will need the following software:

- z/OS 3.1 or later
- Git from Open Enterprise Foundation
- CMake from zOpen
- zoslib from zOpen
- OpenSSL 4.x.x or higher from zOpen
- IBM Clangd compiler 2.2 or higher (C++20 is a hard pre-requisite)

First pull in the RACSHELL repository:

```sh
git clone https://github.com/Mainframe-Renewal-Project/racshell.git
```

Make sure to pull in the SEAR submodule before compile, git doesn't do this automatically:

```sh
git submodule update --init --recursive sear
```

Then kick off the compilation process:

```sh
cmake --preset zos -DZOSLIB:FILEPATH="$ZOSLIB_ROOT/lib/libzoslib.a"
cmake --build --preset zos --target racshell_commands
```

After compilation the commands can be found in the build output directory specified by the CMake preset (./build/zos/).

## Limitations

The list of known limitations:

- RACSHELL does not have onlyat or at command argument equivalents (RRSF), this is because of a limitation in SEAR which itelf is caused by the RACF callable services not exposing this functionality.
- RACSHELL does not support idimap or racmap commands, this is because SEAR doesn't support those features, this will likely change in a future version.
- RACSHELL does not have a gencert command equivalent, we refer to the TSO command `gencert`, OpenSSL commands or PyCA for that. This is caused by an underlying limitation in SEAR.

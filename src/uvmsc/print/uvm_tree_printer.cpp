//----------------------------------------------------------------------
//   Copyright 2014 Fraunhofer-Gesellschaft zur Foerderung
//					der angewandten Forschung e.V.
//   Copyright 2012-2014 NXP B.V.
//   Copyright 2007-2011 Mentor Graphics Corporation
//   Copyright 2007-2011 Cadence Design Systems, Inc.
//   Copyright 2010 Synopsys, Inc.
//   All Rights Reserved Worldwide
//
//   Licensed under the Apache License, Version 2.0 (the
//   "License"); you may not use this file except in
//   compliance with the License.  You may obtain a copy of
//   the License at
//
//       http://www.apache.org/licenses/LICENSE-2.0
//
//   Unless required by applicable law or agreed to in
//   writing, software distributed under the License is
//   distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
//   CONDITIONS OF ANY KIND, either express or implied.  See
//   the License for the specific language governing
//   permissions and limitations under the License.
//----------------------------------------------------------------------

#include <systemc>

#include "uvmsc/print/uvm_tree_printer.h"
#include "uvmsc/base/uvm_default_coreservice_t.h"

//////////////

namespace uvm {

//------------------------------------------------------------------------------
// Class implementation: uvm_tree_printer
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Constructor
//
//! Creates a new instance of #uvm_tree_printer
//------------------------------------------------------------------------------

uvm_tree_printer::uvm_tree_printer( const std::string& name ) : uvm_printer(name)
{
  set_size_enabled(false);
  set_type_name_enabled(false);
  newline = "\n";
}

//------------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------------

uvm_tree_printer::~uvm_tree_printer()
{
}

//------------------------------------------------------------------------------
// member function: emit
//
//! Formats the collected information from prior calls to print_*
//! into tree format.
//------------------------------------------------------------------------------

std::string uvm_tree_printer::emit()
{
  return m_emit_tree(get_indent(), get_separators(), newline);
}

// Shared formatting for tree and line printers.
std::string uvm_printer::m_emit_tree( int indent, const std::string& separators,
                                     const std::string& newline )
{
  m_collect_rows();
  const std::string prefix = get_line_prefix();
  std::string s = prefix;
  std::string user_format;

  const bool single_line = newline.empty() || newline == " ";
  const std::string linefeed = single_line ? newline : newline + prefix;
  const std::string separator_start = separators.substr(0, 1);
  const std::string separator_end = separators.size() > 1 ? separators.substr(1, 1) : "";

  // Header
  user_format = format_header();
  if (!user_format.empty())
    s = s + user_format + linefeed;

  for( unsigned int i = 0; i < m_rows.size(); i++ )
  {
    const uvm_printer_row_info& row = m_rows[i];
    user_format = format_row(row);
    if (user_format.empty())
    {
      s.append(row.level * indent, ' ');

      // Name (id)
      if (get_name_enabled())
      {
        s += row.name;
        if (!row.name.empty() && row.name != "...")
          s = s + ": ";
      }

      // Type Name
      const bool show_type = get_type_name_enabled() && !row.type_name.empty() &&
                             row.type_name != "-" && row.type_name != "...";
      const bool id_in_type = show_type && (row.size == "-" || row.size == "...") &&
                              !row.val.empty() && row.val[0] == '@';
      if (id_in_type)
        s = s + "(" + row.type_name + row.val + ") ";
      else if (show_type)
        s = s + "(" + row.type_name + ") ";

      // Size
      if (get_size_enabled() && !row.size.empty() && row.size != "-")
        s = s + "(" + row.size + ") ";

      const int end_level = i + 1 < m_rows.size() ? m_rows[i+1].level : 0;
      if (end_level > row.level)
      {
        if (row.val != "-" && !id_in_type)
          s += row.val + " ";
        s = s + separator_start + linefeed;
        continue;
      }

      // Value (unconditional)
      s = s + row.val + " " + linefeed;

      // Scope handling
      for (int l = row.level-1; l >= end_level; l--)
      {
        s.append(l * indent, ' ');
        s += separator_end + linefeed;
      }
    }
    else
      s = s + user_format;
  }

  // Footer
  user_format = format_footer();
  if (!user_format.empty())
    s = s + user_format + linefeed;

  if (single_line)
    s += '\n';
  else if (s.size() >= linefeed.size() &&
           s.compare(s.size() - linefeed.size(), linefeed.size(), linefeed) == 0)
    s.resize(s.size() - prefix.size());

  uvm_printer::flush();
  return s;
}

//////////////

//------------------------------------------------------------------------------
// member function: get_default
//
//! Returns the implementation-defined default tree printer.
//------------------------------------------------------------------------------

uvm_handle<uvm_tree_printer> uvm_tree_printer::get_default()
{
  return uvm_coreservice_t::get()->get_uvm_default_tree_printer();
}

//------------------------------------------------------------------------------
// member function: set_default
//
//! Sets the implementation-defined default tree printer.
//------------------------------------------------------------------------------

void uvm_tree_printer::set_default( uvm_handle<uvm_tree_printer> printer )
{
  uvm_coreservice_t::get()->set_uvm_default_tree_printer(printer);
}

std::string uvm_tree_printer::get_type_name() const
{
  return "uvm_tree_printer";
}

void uvm_tree_printer::set_indent( int indent )
{
  m_indent = indent < 0 ? 0 : indent;
}

int uvm_tree_printer::get_indent() const
{
  return m_indent;
}

void uvm_tree_printer::flush()
{
  uvm_printer::flush();
  m_indent = 2;
  m_separators = "{}";
}

void uvm_tree_printer::set_separators( const std::string& separators )
{
  m_separators = separators.substr(0, 2);
}

std::string uvm_tree_printer::get_separators() const
{
  return m_separators;
}

} // namespace uvm

//----------------------------------------------------------------------
//   Copyright 2026 COSEDA Technologies GmbH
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

#include "uvmsc/base/uvm_coreservice_t.h"
#include "uvmsc/base/uvm_default_coreservice_t.h"
#include "uvmsc/print/uvm_line_printer.h"

namespace uvm {

uvm_line_printer::uvm_line_printer( const std::string& name ) : uvm_printer(name)
{
  set_size_enabled(false);
  set_type_name_enabled(false);
}

std::string uvm_line_printer::get_type_name() const
{
  return "uvm_line_printer";
}

uvm_handle<uvm_line_printer> uvm_line_printer::get_default()
{
  return uvm_coreservice_t::get()->get_uvm_default_line_printer();
}

void uvm_line_printer::set_default( uvm_handle<uvm_line_printer> printer )
{
  uvm_coreservice_t::get()->set_uvm_default_line_printer(printer);
}

std::string uvm_line_printer::emit()
{
  return m_emit_tree(0, get_separators(), " ");
}

void uvm_line_printer::flush()
{
  uvm_printer::flush();
  m_separators = "{}";
}

void uvm_line_printer::set_separators( const std::string& separators )
{
  m_separators = separators.substr(0, 2);
}

std::string uvm_line_printer::get_separators() const
{
  return m_separators;
}

} // namespace uvm

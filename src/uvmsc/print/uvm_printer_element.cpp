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

#include "uvmsc/print/uvm_printer_element.h"

namespace uvm {

uvm_printer_element::uvm_printer_element( const std::string& name ) : uvm_object(name)
{
}

void uvm_printer_element::set( const std::string& element_name,
                    const std::string& element_type_name,
                    const std::string& element_size,
                    const std::string& element_value )
{
  set_element_name(element_name);
  set_element_type_name(element_type_name);
  set_element_size(element_size);
  set_element_value(element_value);
}

void uvm_printer_element::set_element_name( const std::string& value )
{
  m_name = value;
}

std::string uvm_printer_element::get_element_name() const
{
  return m_name;
}

void uvm_printer_element::set_element_type_name( const std::string& value )
{
  m_type_name = value;
}

std::string uvm_printer_element::get_element_type_name() const
{
  return m_type_name;
}

void uvm_printer_element::set_element_size( const std::string& value )
{
  m_size = value;
}

std::string uvm_printer_element::get_element_size() const
{
  return m_size;
}

void uvm_printer_element::set_element_value( const std::string& value )
{
  m_value = value;
}

std::string uvm_printer_element::get_element_value() const
{
  return m_value;
}

uvm_printer_element_proxy::uvm_printer_element_proxy( const std::string& name )
  : uvm_structure_proxy<uvm_printer_element>(name)
{
}

void uvm_printer_element_proxy::get_immediate_children( uvm_printer_element* element,
                               std::vector<uvm_printer_element*>& children )
{
  if (element)
    for (const auto& child : element->m_children)
      children.push_back(child.get());
}

} // namespace uvm

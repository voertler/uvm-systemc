//----------------------------------------------------------------------
//   Copyright 2019 COSEDA Technologies GmbH
//   Copyright 2014 Fraunhofer-Gesellschaft zur Foerderung
//					der angewandten Forschung e.V.
//   Copyright 2012-2021 NXP B.V.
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

#include <sstream>

#include "uvmsc/base/uvm_coreservice_t.h"
#include "uvmsc/base/uvm_default_coreservice_t.h"
#include "uvmsc/base/uvm_component.h"
#include "uvmsc/base/uvm_object.h"
#include "uvmsc/print/uvm_printer.h"
#include "uvmsc/base/uvm_globals.h"
#include "uvmsc/misc/uvm_misc.h"
#include "uvmsc/misc/uvm_scope_stack.h"

namespace uvm {

//----------------------------------------------------------------------
// Class implementation: uvm_printer
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// member function: get_default
//
//! Returns the printer used by #uvm_object::print and #uvm_object::sprint
//! when no printer is specified.
//
//----------------------------------------------------------------------
uvm_handle<uvm_printer> uvm_printer::get_default()
{
  return uvm_coreservice_t::get()->get_default_printer();
}

//----------------------------------------------------------------------
// member function: set_default
//
//! Sets the default printer. The core service retains a handle to the printer.
//! Passing a null pointer restores the default table printer.
//
//----------------------------------------------------------------------
void uvm_printer::set_default( uvm_handle<uvm_printer> printer )
{
  uvm_coreservice_t::get()->set_default_printer(printer);
}


//----------------------------------------------------------------------
// member function: print_field
//
//! Prints an integral field (of maximum default size of 4096 bits)
//!
//! \p name  - The name of the field.
//! \p value - The value of the field.
//! \p size  - The number of bits of the field (maximum is 4096).
//! \p radix - The radix to use for printing. The default radix is used
//!           if no radix is specified.
//! \p scope_separator - is used to find the leaf name since many printers only
//!           print the leaf name of a field.  Typical values for the separator
//!           are . (dot) or [ (open bracket).
//----------------------------------------------------------------------

void uvm_printer::print_field( const std::string& name,
                               const uvm_bitstream_t& value,
                               int size,
                               uvm_radix_enum radix,
                               const char* scope_separator,
                               const std::string& type_name ) const
{
  uvm_printer_row_info row_info;
  std::string sz_str, val_str;
  std::string loc_type_name = type_name;

  if(!name.empty())
  {
    m_scope.set_arg(name);
    //name = m_scope.get(); // not possible now to return name
  }

  if(loc_type_name.empty())
  {
    if(radix == UVM_TIME)
      loc_type_name ="time";
    else if(radix == UVM_STRING)
      loc_type_name ="string";
    else
      loc_type_name ="int";
  }

  if (size == -1)
    size = value.length();

  std::ostringstream str;
  str << size;
  sz_str = str.str(); //itoa

  if(radix == UVM_NORADIX)
    radix = get_default_radix();

  val_str = uvm_vector_to_string( value, size, radix,
                                  get_radix_enabled() ? get_radix_string(radix) : "");

  row_info.level = m_scope.depth();
  row_info.name = adjust_name(m_scope.get(), scope_separator);
  row_info.type_name = loc_type_name;
  row_info.size = sz_str;
  row_info.val = val_str;

  print_generic_element(row_info.name, row_info.type_name, row_info.size, row_info.val);
}

//----------------------------------------------------------------------
// member function: print_field_int
//
//! Prints an integral field (up to 64 bits)
//!
//! \p name  - The name of the field.
//! \p value - The value of the field.
//! \p size  - The number of bits of the field (maximum is 64).
//! \p radix - The radix to use for printing. The default radix is used
//!           if no radix is specified.
//! \p scope_separator - is used to find the leaf name since many printers only
//!           print the leaf name of a field.  Typical values for the separator
//!           are . (dot) or [ (open bracket).
//----------------------------------------------------------------------

void uvm_printer::print_field_int( const std::string& name,
                                   const uvm_integral_t& value,
                                   int size,
                                   uvm_radix_enum radix,
                                   const char* scope_separator,
                                   const std::string& type_name ) const
{
  uvm_printer_row_info row_info;
  std::string sz_str, val_str;
  std::string loc_type_name = type_name;

  if(!name.empty())
  {
    m_scope.set_arg(name);
    //name = m_scope.get(); // TODO - not possible now to return name
  }

  if(loc_type_name.empty())
  {
    if(radix == UVM_TIME)
      loc_type_name ="time";
    else if(radix == UVM_STRING)
      loc_type_name ="string";
    else
      loc_type_name ="int";
  }

  if (size == -1)
    size = value.length();

  std::ostringstream str;
  str << size;
  sz_str = str.str(); //itoa

  if(radix == UVM_NORADIX)
    radix = get_default_radix();

  val_str = uvm_vector_to_string( value, size, radix,
                                  get_radix_enabled() ? get_radix_string(radix) : "");

  row_info.level = m_scope.depth();
  row_info.name = adjust_name(m_scope.get(), scope_separator);
  row_info.type_name = loc_type_name;
  row_info.size = sz_str;
  row_info.val = val_str;

  print_generic_element(row_info.name, row_info.type_name, row_info.size, row_info.val);
}


//----------------------------------------------------------------------
// member function: print_real
//
//! Prints a real-value field.
//----------------------------------------------------------------------

void uvm_printer::print_real( const std::string& name,
                              double value,
                              const char* scope_separator ) const
{
  uvm_printer_row_info row_info;

  if (!name.empty() && name != "...")
  {
    m_scope.set_arg(name);
    //name = m_scope.get(); // no need to return changed name
  }

  std::ostringstream str_size;
  str_size << sizeof(value)*CHAR_BIT;

  std::ostringstream str_val;
  str_val << value;

  row_info.level = m_scope.depth();
  row_info.name = adjust_name(m_scope.get(), scope_separator);
  row_info.type_name = "double";
  row_info.size = str_size.str();
  row_info.val = str_val.str();

  print_generic_element(row_info.name, row_info.type_name, row_info.size, row_info.val);
}

//----------------------------------------------------------------------
// member function: print_double
//
//! Prints a real-value field.
//----------------------------------------------------------------------

void uvm_printer::print_double( const std::string& name,
                              double value,
                              const char* scope_separator ) const

{
  print_real(name, value, scope_separator);
}

//----------------------------------------------------------------------
// member function: print_object
//
//! Prints the object
//----------------------------------------------------------------------

void uvm_printer::print_object( const std::string& name,
                                uvm_object* obj,
                                const char* scope_separator ) const
{
  if(obj != nullptr)
    print_object(name, *obj, scope_separator);
  else
    print_generic_element(adjust_name(name, scope_separator), "object", "-", "<null>");
}

void uvm_printer::print_object( const std::string& name,
                                const uvm_object& obj,
                                const char* scope_separator ) const
{
  uvm_printer* printer = const_cast<uvm_printer*>(this);
  print_object_header(name, obj, scope_separator);

  const auto policy = get_recursion_policy();
  const int limit = get_max_depth();
  const auto depth = m_print_path.size();
  if( policy != UVM_REFERENCE &&
      (policy != UVM_SHALLOW || depth == 0) &&
      (limit < 0 || depth < static_cast<unsigned int>(limit)) &&
      m_print_path.count(&obj) == 0 )
  {
    m_print_path.insert(&obj);
    try
    {
      if(name.empty())
        m_scope.down(obj.get_name());
      else
        m_scope.down(name);

      // Handle children of the component.
      const uvm_component* comp = dynamic_cast<const uvm_component*>(&obj);
      if(comp != nullptr)
      {
        std::string lname;
        if (comp->get_first_child(lname))
          do
          {
            const uvm_component* child_comp = comp->get_child(lname);
            if(child_comp->print_enabled)
              this->print_object("", *child_comp);
          }
          while (comp->get_next_child(lname));
      }

      // Print members of the object.
      obj.sprint(printer);

      if( !name.empty() && name[0] == '[' )
        m_scope.up("[");
      else
        m_scope.up(".");

      m_print_path.erase(&obj);
    }
    catch (...)
    {
      printer->flush();
      throw;
    }
  }
  printer->pop_element();
}

//----------------------------------------------------------------------
// member function: print_object_header
//
//! Print the object header
//----------------------------------------------------------------------

void uvm_printer::print_object_header( const std::string& name,
                                       const uvm_object& obj,
                                       const char* scope_separator ) const
{
  std::string lname = name;
  const bool is_root = get_top_element() == nullptr;
  if(is_root && get_root_enabled())
    lname = obj.get_full_name();
  else if(is_root || lname.empty())
    lname = obj.get_name();

  if(lname.empty())
    lname = "<unnamed>";

  m_scope.set_arg(lname);
  if(!is_root)
    lname = adjust_name(m_scope.get(), scope_separator);

  const_cast<uvm_printer*>(this)->push_element(
    lname, obj.get_type_name(), "-", get_id_enabled() ? uvm_object_value_str(&obj) : "-");
}

//----------------------------------------------------------------------
// member function: print_string
//
//! Prints a string field.
//----------------------------------------------------------------------

void uvm_printer::print_string( const std::string& name,
                                const std::string& value,
                                const char* scope_separator ) const
{
  uvm_printer_row_info row_info;
  std::string lname = name;

  if(!name.empty())
    m_scope.set_arg(name);

  row_info.level = m_scope.depth();
  row_info.name = adjust_name(m_scope.get(),scope_separator);
  row_info.type_name = "string";

  std::ostringstream str;
  str << value.length();

  row_info.size = str.str();
  row_info.val = (value.empty() ? "\"\"" : value);

  print_generic_element(row_info.name, row_info.type_name, row_info.size, row_info.val);
}

//----------------------------------------------------------------------
// member function: print_time
//
//! Prints a time value. name is the name of the field, and value is the
//! value to print.
//----------------------------------------------------------------------

void uvm_printer::print_time( const std::string& name,
                              const sc_core::sc_time& value,
                              const char* scope_separator ) const
{
  const double t = value.to_seconds();
  print_real(name, t, scope_separator);
}

//----------------------------------------------------------------------
// member function: print_generic
//
//! Prints a field having the given \p name, \p type_name, \p size, and \p value.
//----------------------------------------------------------------------

void uvm_printer::print_generic( const std::string& name,
                                 const std::string& type_name,
                                 int size,
                                 const std::string& value,
                                 const char* scope_separator ) const
{
  uvm_printer_row_info row_info;
  std::string lname = name;

  if (!name.empty() && name != "...")
  {
    m_scope.set_arg(name);
    lname = m_scope.get();
  }

  std::ostringstream str;
  str << size;
  row_info.level = m_scope.depth();
  row_info.name = adjust_name(lname, scope_separator);
  row_info.type_name = type_name;
  row_info.size = (size == -2 ? "..." : str.str());
  row_info.val = (value.empty() ? "\"\"" : value);

  print_generic_element(row_info.name, row_info.type_name, row_info.size, row_info.val);
}

//----------------------------------------------------------------------
// member function: emit
//
//! Emits a string representing the contents of an object
//! in a format defined by an extension of this object.
//----------------------------------------------------------------------

std::string uvm_printer::emit()
{
  uvm_report_error("NO_OVERRIDE","emit() method not overridden in printer subtype");
  return "";
}

//----------------------------------------------------------------------
// member function: format_row
//
//! Hook for producing custom output of a single field (row).
//----------------------------------------------------------------------

std::string uvm_printer::format_row( const uvm_printer_row_info& row )
{
  return "";
}

//----------------------------------------------------------------------
// member function: format_header
//
//! Hook to override base header with a custom header.
//----------------------------------------------------------------------

std::string uvm_printer::format_header()
{
  return "";
}

//----------------------------------------------------------------------
// member function: format_footer
//
//! Hook to override base footer with a custom footer.
//----------------------------------------------------------------------

std::string uvm_printer::format_footer()
{
  return "";
}

//----------------------------------------------------------------------
// member function: adjust_name
//
//! Prints a field's name, or \p id, which is the full instance name.
//! The intent of the separator is to mark where the leaf name starts if the
//! printer if configured to print only the leaf name of the identifier.
//----------------------------------------------------------------------

std::string uvm_printer::adjust_name( const std::string& id,
                                 const char* scope_separator ) const
{
  if ( (get_root_enabled() && (m_scope.depth() == 0 )) || id == "...")
    return id;
  return uvm_leaf_scope(id, scope_separator);
}

//----------------------------------------------------------------------
// member function: print_array_header
//
//! Prints the header of an array. This function is called before each
//! individual element is printed. print_array_footer is called to mark the
//! completion of array printing.
//----------------------------------------------------------------------

void uvm_printer::print_array_header( const std::string& name,
                                      int    size,
                                      const std::string& arraytype,
                                      const char* scope_separator ) const
{
  uvm_printer_row_info row_info;

  if(!name.empty())
    m_scope.set_arg(name);

  row_info.level = m_scope.depth();
  row_info.name = adjust_name(m_scope.get(),scope_separator);
  row_info.type_name = arraytype;

  std::ostringstream str;
  str << size;

  row_info.size = str.str();
  row_info.val = "-";

  const_cast<uvm_printer*>(this)->push_element(row_info.name, row_info.type_name, row_info.size, row_info.val);

  m_scope.down(name);
  ++m_array_depth;
}

//----------------------------------------------------------------------
// member function: print_array_range
//
//! Prints a range using ellipses for values. This method is used when honoring
//! get_begin_elements() and get_end_elements() for large arrays.
//!
//! This function should be called after #begin_elements have been printed
//! and before #end_elements have been printed.
//----------------------------------------------------------------------

void uvm_printer::print_array_range( int min, int max ) const
{
  if(min == -1 && max == -1)
     return;
  if(min == -1)
     min = max;
  if(max == -1)
     max = min;
  if(max < min)
     return;
  print_generic("...", "...", -2, "...");
}

//----------------------------------------------------------------------
// member function: print_array_footer
//
//! Prints the header of a footer. This function marks the end of an array
//! print. Generally, there is no output associated with the array footer, but
//! this method lets the printer know that the array printing is complete.
//----------------------------------------------------------------------

void uvm_printer::print_array_footer( int size ) const
{
  if (m_array_depth)
  {
    m_scope.up();
    --m_array_depth;
    const_cast<uvm_printer*>(this)->pop_element();
  }
}


////////////////////////////////////////////////////////////////////////
//////// Implementation-defined member functions start here ////////////
////////////////////////////////////////////////////////////////////////

//----------------------------------------------------------------------
// Constructor
//----------------------------------------------------------------------

uvm_printer::uvm_printer( const std::string& name ) : uvm_object(name)
{
#ifdef UVM_DEFAULT_RADIX_SV
  // IEEE 1800.2-2020, Table 2
  m_radix_strings = {
    {UVM_DEC, "'d"}, {UVM_BIN, "'b"}, {UVM_OCT, "'o"},
    {UVM_UNSIGNED, "'d"}, {UVM_HEX, "'h"}
  };
#else
  m_radix_strings = {
    {UVM_DEC, "0d"}, {UVM_BIN, "0b"}, {UVM_OCT, "0o"},
    {UVM_UNSIGNED, "0d"}, {UVM_HEX, "0x"}
  };
#endif
}

//---------------------------------------------------------------------
// Destructor
//---------------------------------------------------------------------

uvm_printer::~uvm_printer() = default;

//----------------------------------------------------------------------
// Element stack and printer configuration
//----------------------------------------------------------------------

void uvm_printer::flush()
{
  m_print_path.clear();
  m_stack.clear();
  m_root.reset();
  m_rows.clear();
  m_scope = uvm_scope_stack();
  m_array_depth = 0;
}

void uvm_printer::set_radix_string( uvm_radix_enum radix, std::string prefix )
{
  m_radix_strings[radix] = std::move(prefix);
}

std::string uvm_printer::get_radix_string( uvm_radix_enum radix ) const
{
  auto it = m_radix_strings.find(radix);
  return it == m_radix_strings.end() ? "" : it->second;
}

void uvm_printer::print_real( const std::string& name, float value,
                              const char* scope_separator ) const
{
  std::ostringstream text;
  text << value;
  print_generic(name, "float", sizeof(value) * CHAR_BIT, text.str(), scope_separator);
}

void uvm_printer::print_float( const std::string& name, float value,
                               const char* scope_separator ) const
{
  print_real(name, value, scope_separator);
}

void uvm_printer::print_generic_element( const std::string& name,
                                         const std::string& type_name,
                                         const std::string& size,
                                         const std::string& value ) const
{
  auto printer = const_cast<uvm_printer*>(this);
  printer->push_element(name, type_name, size, value);
  printer->pop_element();
}

void uvm_printer::push_element( const std::string& name, const std::string& type_name,
                                const std::string& size, const std::string& value )
{
  auto element = std::make_unique<uvm_printer_element>();
  element->set(name, type_name, size, value);
  auto top = element.get();
  if (m_stack.empty())
    m_root = std::move(element);
  else
    m_stack.back()->m_children.push_back(std::move(element));
  m_stack.push_back(top);
}

void uvm_printer::pop_element()
{
  if (m_stack.size() > 1)
    m_stack.pop_back();
}

uvm_printer_element* uvm_printer::get_bottom_element() const
{
  return m_root.get();
}

uvm_printer_element* uvm_printer::get_top_element() const
{
  return m_stack.empty() ? nullptr : m_stack.back();
}

// Preserve the row formatting hooks for existing printer subclasses.
void uvm_printer::m_collect_rows()
{
  m_rows.clear();
  if (m_root)
    m_append_rows(*m_root, 0);
}

void uvm_printer::m_append_rows( const uvm_printer_element& element, int level )
{
  m_rows.push_back({level, element.get_element_name(), element.get_element_type_name(),
                    element.get_element_size(), element.get_element_value()});
  for (const auto& child : element.m_children)
    m_append_rows(*child, level + 1);
}

//----------------------------------------------------------------------
// Utility methods - Implementation defined
//----------------------------------------------------------------------


//----------------------------------------------------------------------
// member function: istop
//----------------------------------------------------------------------

bool uvm_printer::istop() const
{
  return m_print_path.empty();
}

void uvm_printer::set_name_enabled( bool value )
{
  m_name_enabled = value;
}

bool uvm_printer::get_name_enabled() const
{
  return m_name_enabled;
}

void uvm_printer::set_type_name_enabled( bool value )
{
  m_type_name_enabled = value;
}

bool uvm_printer::get_type_name_enabled() const
{
  return m_type_name_enabled;
}

void uvm_printer::set_size_enabled( bool value )
{
  m_size_enabled = value;
}

bool uvm_printer::get_size_enabled() const
{
  return m_size_enabled;
}

void uvm_printer::set_id_enabled( bool value )
{
  m_id_enabled = value;
}

bool uvm_printer::get_id_enabled() const
{
  return m_id_enabled;
}

void uvm_printer::set_radix_enabled( bool value )
{
  m_radix_enabled = value;
}

bool uvm_printer::get_radix_enabled() const
{
  return m_radix_enabled;
}

void uvm_printer::set_root_enabled( bool value )
{
  m_root_enabled = value;
}

bool uvm_printer::get_root_enabled() const
{
  return m_root_enabled;
}

void uvm_printer::set_default_radix( uvm_radix_enum value )
{
  m_default_radix = value;
}

uvm_radix_enum uvm_printer::get_default_radix() const
{
  return m_default_radix;
}

void uvm_printer::set_recursion_policy( uvm_recursion_policy_enum value )
{
  m_recursion_policy = value;
}

uvm_recursion_policy_enum uvm_printer::get_recursion_policy() const
{
  return m_recursion_policy;
}

void uvm_printer::set_max_depth( int value )
{
  m_max_depth = value;
}

int uvm_printer::get_max_depth() const
{
  return m_max_depth;
}

void uvm_printer::set_file( UVM_FILE value )
{
  m_file = value;
}

UVM_FILE uvm_printer::get_file() const
{
  return m_file;
}

void uvm_printer::set_line_prefix( const std::string& value )
{
  m_line_prefix = value;
}

std::string uvm_printer::get_line_prefix() const
{
  return m_line_prefix;
}

void uvm_printer::set_begin_elements( int elements )
{
  m_begin_elements = elements;
}

int uvm_printer::get_begin_elements() const
{
  return m_begin_elements;
}

void uvm_printer::set_end_elements( int elements )
{
  m_end_elements = elements;
}

int uvm_printer::get_end_elements() const
{
  return m_end_elements;
}

} /* namespace uvm */

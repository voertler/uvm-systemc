//----------------------------------------------------------------------
//   Copyright 2012-2015 NXP B.V.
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

#ifndef UVM_PRINTER_H_
#define UVM_PRINTER_H_

#include <map>
#include <set>
#include <vector>
#include <memory>
#include <systemc>

#include "uvmsc/base/uvm_object_globals.h"
#include "uvmsc/print/uvm_printer_element.h"
#include "uvmsc/base/uvm_object.h"
#include "uvmsc/base/uvm_handle.h"
#include "uvmsc/misc/uvm_scope_stack.h"

//////////////

namespace uvm {

// forward declaration
class uvm_object;

typedef struct {
  int    level;
  std::string name;
  std::string type_name;
  std::string size;
  std::string val;
} uvm_printer_row_info;


//------------------------------------------------------------------------------
// Class: uvm_printer
//
//! The class #uvm_printer provides an interface for printing objects of type
//! #uvm_object in various formats. Subtypes of #uvm_printer implement
//! different print formats or policies.
//------------------------------------------------------------------------------

class uvm_printer : public uvm_object
{
 public:
  friend class uvm_object;

  //--------------------------------------------------------------------------
  // UVM Standard LRM API below
  //--------------------------------------------------------------------------

  uvm_printer( const std::string& name = "" );
  ~uvm_printer() override;
  static uvm_handle<uvm_printer> get_default();

  static void set_default( uvm_handle<uvm_printer> printer );

  //--------------------------------------------------------------------------
  // Group: Methods for printer usage
  //--------------------------------------------------------------------------

  virtual void print_field( const std::string& name,
                            const uvm_bitstream_t& value,
                            int size = -1, // TODO default size not part of standard, but convenient?
                            uvm_radix_enum radix = UVM_NORADIX,
                            const char* scope_separator = ".",
                            const std::string& type_name = "" ) const;

  virtual void print_field_int( const std::string& name,
                                const uvm_integral_t& value,
                                int size = -1, // TODO default size not part of standard, but convenient?
                                uvm_radix_enum radix = UVM_NORADIX,
                                const char* scope_separator = ".",
                                const std::string& type_name = "" ) const;

  virtual void print_real( const std::string& name,
                           double value,
                           const char* scope_separator = "." ) const;

  virtual void print_real( const std::string& name, float value,
                           const char* scope_separator = "." ) const;

  virtual void print_float( const std::string& name, float value,
                            const char* scope_separator = "." ) const;

  virtual void print_object( const std::string& name, uvm_object* value,
                             const char* scope_separator = "." ) const;

  virtual void print_double( const std::string& name,
                             double value,
                             const char* scope_separator = "." ) const;

  virtual void print_object( const std::string& name,
                             const uvm_object& value,
                             const char* scope_separator = "." ) const;

  virtual void print_object_header( const std::string& name,
                                    const uvm_object& value,
                                    const char* scope_separator = "." ) const;

  virtual void print_string( const std::string& name,
                             const std::string& value,
                             const char* scope_separator = "." ) const;

  virtual void print_time( const std::string& name,
                           const sc_core::sc_time& value,
                           const char* scope_separator = "." ) const;

  virtual void print_generic( const std::string& name,
                              const std::string& type_name,
                              int size,
                              const std::string& value,
                              const char* scope_separator = "." ) const;

  //--------------------------------------------------------------------------
  // Group: Methods for printer subtyping
  //--------------------------------------------------------------------------

  virtual std::string emit();

  virtual std::string format_row( const uvm_printer_row_info& row );

  virtual std::string format_header();

  virtual std::string format_footer();

  std::string adjust_name( const std::string& id,
                           const char* scope_separator = "." ) const;

  virtual void print_array_header( const std::string& name,
                                   int size,
                                   const std::string& arraytype = "array",
                                   const char* scope_separator = "." ) const;

  void print_array_range( int min, int max ) const;

  void print_array_footer( int size = 0 ) const;

  virtual void print_generic_element( const std::string& name,
                                      const std::string& type_name,
                                      const std::string& size,
                                      const std::string& value ) const;

  virtual void flush();

  // Group: Printer configuration
  virtual void set_name_enabled( bool value );
  virtual bool get_name_enabled() const;

  virtual void set_type_name_enabled( bool value );
  virtual bool get_type_name_enabled() const;

  virtual void set_size_enabled( bool value );
  virtual bool get_size_enabled() const;

  virtual void set_id_enabled( bool value );
  virtual bool get_id_enabled() const;

  virtual void set_radix_enabled( bool value );
  virtual bool get_radix_enabled() const;

  virtual void set_root_enabled( bool value );
  virtual bool get_root_enabled() const;

  virtual void set_default_radix( uvm_radix_enum value );
  virtual uvm_radix_enum get_default_radix() const;

  virtual void set_recursion_policy( uvm_recursion_policy_enum value );
  virtual uvm_recursion_policy_enum get_recursion_policy() const;

  virtual void set_max_depth( int value );
  virtual int get_max_depth() const;

  virtual void set_file( UVM_FILE value );
  virtual UVM_FILE get_file() const;

  virtual void set_line_prefix( const std::string& value );
  virtual std::string get_line_prefix() const;

  virtual void set_begin_elements( int elements = 5 );
  virtual int get_begin_elements() const;

  virtual void set_end_elements( int elements = 5 );
  virtual int get_end_elements() const;

  virtual void set_radix_string( uvm_radix_enum radix, std::string prefix );
  virtual std::string get_radix_string( uvm_radix_enum radix ) const;

  // Group: Element stack
  virtual void push_element( const std::string& name, const std::string& type_name,
                             const std::string& size, const std::string& value = "" );
  virtual void pop_element();

 protected:
  virtual uvm_printer_element* get_bottom_element() const;
  virtual uvm_printer_element* get_top_element() const;

  // Implementation-defined formatting support
  using m_row_vecT = std::vector<uvm_printer_row_info>;
  using m_row_vecItT = m_row_vecT::iterator;
  m_row_vecT m_rows;
  void m_collect_rows();

 private:
  friend class uvm_line_printer;
  friend class uvm_tree_printer;

  std::string m_emit_tree( int indent, const std::string& separators,
                           const std::string& newline );
  bool istop() const;
  void m_append_rows( const uvm_printer_element& element, int level );
  // Only objects on the current print path count towards the recursion depth.
  mutable std::set<const uvm_object*> m_print_path;
  mutable uvm_scope_stack m_scope;
  mutable unsigned int m_array_depth = 0;
  mutable std::unique_ptr<uvm_printer_element> m_root;
  mutable std::vector<uvm_printer_element*> m_stack;
  std::map<uvm_radix_enum, std::string> m_radix_strings;
  bool m_name_enabled = true;
  bool m_type_name_enabled = true;
  bool m_size_enabled = true;
  bool m_id_enabled = true;
  bool m_radix_enabled = true;
  bool m_root_enabled = true;
  uvm_radix_enum m_default_radix = UVM_HEX;
  uvm_recursion_policy_enum m_recursion_policy = UVM_DEFAULT_POLICY;
  int m_max_depth = -1;
  UVM_FILE m_file = &std::cout;
  std::string m_line_prefix;
  int m_begin_elements = 5;
  int m_end_elements = 5;
};

} // namespace uvm

#endif /* UVM_PRINTER_H_ */

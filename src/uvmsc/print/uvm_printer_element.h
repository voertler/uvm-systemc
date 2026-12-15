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

#ifndef UVM_PRINTER_ELEMENT_H_
#define UVM_PRINTER_ELEMENT_H_

#include <memory>
#include <vector>
#include "uvmsc/base/uvm_object.h"

namespace uvm {

class uvm_printer_element : public uvm_object
{
 public:
  uvm_printer_element( const std::string& name = "" );

  virtual void set( const std::string& element_name = "",
                    const std::string& element_type_name = "",
                    const std::string& element_size = "",
                    const std::string& element_value = "" );


  virtual void set_element_name( const std::string& value );
  virtual std::string get_element_name() const;

  virtual void set_element_type_name( const std::string& value );
  virtual std::string get_element_type_name() const;

  virtual void set_element_size( const std::string& value );
  virtual std::string get_element_size() const;

  virtual void set_element_value( const std::string& value );
  virtual std::string get_element_value() const;

 private:
  friend class uvm_printer;
  friend class uvm_printer_element_proxy;
  std::string m_name;
  std::string m_type_name;
  std::string m_size;
  std::string m_value;
  std::vector<std::unique_ptr<uvm_printer_element>> m_children;
};

template <typename T>
class uvm_structure_proxy : public uvm_object
{
 public:
  using uvm_object::uvm_object;
  virtual void get_immediate_children( T* object, std::vector<T*>& children ) = 0;
};

class uvm_printer_element_proxy : public uvm_structure_proxy<uvm_printer_element>
{
 public:
  uvm_printer_element_proxy( const std::string& name = "" );

  void get_immediate_children( uvm_printer_element* element,
                               std::vector<uvm_printer_element*>& children ) override;
};

} // namespace uvm

#endif

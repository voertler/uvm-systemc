//----------------------------------------------------------------------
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

#ifndef UVM_TREE_PRINTER_H_
#define UVM_TREE_PRINTER_H_

#include <memory>
#include <systemc>

#include "uvmsc/print/uvm_printer.h"


//////////////

namespace uvm {


//------------------------------------------------------------------------------
// Class: uvm_tree_printer
//
//! By overriding various methods of the #uvm_printer base class,
//! the tree printer prints output in a tree format.
//------------------------------------------------------------------------------

class uvm_tree_printer: public uvm_printer
{
 public:
  std::string get_type_name() const override;
  static uvm_handle<uvm_tree_printer> get_default();
  static void set_default( uvm_handle<uvm_tree_printer> printer );

  uvm_tree_printer( const std::string& name = "" );
  ~uvm_tree_printer() override;
  std::string emit() override;
  virtual void set_indent( int indent );
  virtual int get_indent() const;

  void flush() override;

  virtual void set_separators( const std::string& separators );
  virtual std::string get_separators() const;

 protected:
  std::string newline;

 private:
  std::string m_separators = "{}";
  int m_indent = 2;
};

//////////////


} // namespace uvm

#endif /* UVM_TREE_PRINTER_H_ */

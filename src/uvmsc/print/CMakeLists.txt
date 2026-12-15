target_sources (uvm-systemc PRIVATE
  uvm_line_printer.cpp
  uvm_printer.cpp
  uvm_printer_element.cpp
  uvm_table_printer.cpp
  uvm_tree_printer.cpp
  uvm_line_printer.h
  uvm_print.h
  uvm_printer.h
  uvm_printer_element.h
  uvm_table_printer.h
  uvm_tree_printer.h)

install_headers (
  uvm_line_printer.h
  uvm_print.h
  uvm_printer.h
  uvm_printer_element.h
  uvm_table_printer.h
  uvm_tree_printer.h)

/*
 * Copyright (c) 2026 Triad National Security, LLC, as operator of Los Alamos
 * National Laboratory with the U.S. Department of Energy/National Nuclear
 * Security Administration. All Rights Reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * with the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
 * sell copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. Neither the name of TRIAD, Los Alamos National Laboratory, LANL, the
 *    U.S. Government, nor the names of its contributors may be used to endorse
 *    or promote products derived from this software without specific prior
 *    written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS "AS IS" AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO
 * EVENT SHALL THE COPYRIGHT HOLDERS OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
 * INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#pragma once

#include "vfs.h"

#include <memory>
#include <mutex>

FileMap* ParseAppendedArray(RandomAccessFile* file, const std::string& name,
                            DataType type, CompressionType codec,
                            EncodingType enc, DataType header_type,
                            uint64_t offset);

class ArrayParser {
 public:
  ArrayParser(const std::string& name, DataType type, CompressionType codec,
              EncodingType enc, DataType header_type, uint64_t off)
      : name_(name),
        type_(type),
        codec_(codec),
        enc_(enc),
        header_type_(header_type),
        off_(off) {}
  FileMap* GetOrParse(RandomAccessFile* file);
  ~ArrayParser() {}

 private:
  const std::string name_;
  const DataType type_;
  const CompressionType codec_;
  const EncodingType enc_;
  const DataType header_type_;
  const uint64_t off_;
  std::once_flag init_flag_;
  std::unique_ptr<FileMap> map_;
};

inline FileMap* ArrayParser::GetOrParse(RandomAccessFile* file) {
  std::call_once(init_flag_, [this, file] {
    map_.reset(ParseAppendedArray(file, name_, type_, codec_, enc_,
                                  header_type_, off_));
  });
  return map_.get();
}

VtkTree* ParseVtkFile(const char* fname, const char* point_arr_filter_str,
                      const char* cell_arr_filter_str);

class Parser {
 public:
  Parser(const char* fname, const char* point_arr_filter_str,
         const char* cell_arr_filter_str)
      : fname_(fname),
        point_arr_filter_str_(point_arr_filter_str),
        cell_arr_filter_str_(cell_arr_filter_str) {}
  VtkTree* GetOrParse();
  ~Parser() {}

 private:
  const char* fname_;
  const char* point_arr_filter_str_;
  const char* cell_arr_filter_str_;
  std::once_flag init_flag_;
  std::unique_ptr<VtkTree> tree_;
};

inline VtkTree* Parser::GetOrParse() {
  std::call_once(init_flag_, [this] {
    tree_.reset(
        ParseVtkFile(fname_, point_arr_filter_str_, cell_arr_filter_str_));
  });
  return tree_.get();
}

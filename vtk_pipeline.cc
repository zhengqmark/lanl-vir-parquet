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

#include <vtkDataArraySelection.h>
#include <vtkNew.h>
#include <vtkXMLStructuredGridReader.h>

#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

int os_drop_caches() {
  int fd = open("/proc/sys/vm/drop_caches", O_WRONLY);
  if (fd == -1) {
    perror("open drop_caches");
    exit(EXIT_FAILURE);
  }

  if (write(fd, "3\n", 2) != 2) {
    perror("write drop_caches");
    close(fd);
    exit(EXIT_FAILURE);
  }

  return close(fd);
}

uint64_t current_micros() {
  uint64_t result;
  struct timeval tv;
  gettimeofday(&tv, NULL);
  result = (uint64_t)tv.tv_sec * 1000000 + tv.tv_usec;
  return result;
}

void run_pipeline(const std::string& fname, const std::string& colname) {
  uint64_t start = current_micros();
  vtkNew<vtkXMLStructuredGridReader> reader;
  reader->SetFileName(fname.c_str());
  reader->UpdateInformation();
  reader->GetCellDataArraySelection()->DisableAllArrays();
  reader->GetPointDataArraySelection()->DisableAllArrays();
  reader->GetPointDataArraySelection()->EnableArray(colname.c_str());
  reader->Update();
  uint64_t dura = current_micros() - start;
  fprintf(stdout, "f=%s (arr_length=%ld)\n", fname.c_str(),
          long(reader->GetNumberOfPoints()));
  fprintf(stdout, "Read time=%.3f ms\n", (double)dura / 1000);
}

int main(int argc, char* argv[]) {
  if (argc < 3) exit(EXIT_FAILURE);
  os_drop_caches();
  run_pipeline(argv[1], argv[2]);
  return 0;
}

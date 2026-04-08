// Copyright (c) 2024 ACM Class, SJTU

namespace sjtu {

class BuddyAllocator {
public:
  BuddyAllocator(int ram_size, int min_block_size) {
    this->ram_size = ram_size;
    this->min_block_size = min_block_size;
    this->N = ram_size / min_block_size;
    
    max_free = new int[4 * N + 1];
    lazy = new int[4 * N + 1];
    
    build(1, ram_size);
  }

  ~BuddyAllocator() {
    delete[] max_free;
    delete[] lazy;
  }

  int malloc(int size) {
    if (size > ram_size) return -1;
    return malloc_op(1, ram_size, 0, size);
  }

  int malloc_at(int addr, int size) {
    if (size > ram_size) return -1;
    if (malloc_at_op(1, ram_size, 0, addr, size)) {
      return addr;
    }
    return -1;
  }

  void free_at(int addr, int size) {
    if (size > ram_size) return;
    free_at_op(1, ram_size, 0, addr, size);
  }

private:
  int ram_size;
  int min_block_size;
  int N;
  int* max_free;
  int* lazy;

  void build(int node, int node_size) {
    max_free[node] = node_size;
    lazy[node] = -1;
    if (node_size == min_block_size) {
      return;
    }
    build(2 * node, node_size / 2);
    build(2 * node + 1, node_size / 2);
  }

  void push_down(int node, int node_size) {
    if (lazy[node] != -1) {
      lazy[2 * node] = lazy[node];
      lazy[2 * node + 1] = lazy[node];
      if (lazy[node] == 0) {
        max_free[2 * node] = 0;
        max_free[2 * node + 1] = 0;
      } else {
        max_free[2 * node] = node_size / 2;
        max_free[2 * node + 1] = node_size / 2;
      }
      lazy[node] = -1;
    }
  }

  void push_up(int node, int node_size) {
    if (max_free[2 * node] == node_size / 2 && max_free[2 * node + 1] == node_size / 2) {
      max_free[node] = node_size;
    } else {
      int left_free = max_free[2 * node];
      int right_free = max_free[2 * node + 1];
      max_free[node] = (left_free > right_free) ? left_free : right_free;
    }
  }

  int malloc_op(int node, int node_size, int node_addr, int size) {
    if (max_free[node] < size) return -1;
    if (node_size == size) {
      lazy[node] = 0;
      max_free[node] = 0;
      return node_addr;
    }
    push_down(node, node_size);
    int res = -1;
    if (max_free[2 * node] >= size) {
      res = malloc_op(2 * node, node_size / 2, node_addr, size);
    } else {
      res = malloc_op(2 * node + 1, node_size / 2, node_addr + node_size / 2, size);
    }
    push_up(node, node_size);
    return res;
  }

  bool malloc_at_op(int node, int node_size, int node_addr, int target_addr, int size) {
    if (node_size == size) {
      if (node_addr == target_addr) {
        if (max_free[node] == size) {
          lazy[node] = 0;
          max_free[node] = 0;
          return true;
        } else {
          return false;
        }
      }
      return false;
    }
    push_down(node, node_size);
    bool res = false;
    int mid = node_addr + node_size / 2;
    if (target_addr < mid) {
      res = malloc_at_op(2 * node, node_size / 2, node_addr, target_addr, size);
    } else {
      res = malloc_at_op(2 * node + 1, node_size / 2, mid, target_addr, size);
    }
    push_up(node, node_size);
    return res;
  }

  void free_at_op(int node, int node_size, int node_addr, int target_addr, int size) {
    if (node_size == size) {
      if (node_addr == target_addr) {
        lazy[node] = 1;
        max_free[node] = size;
        return;
      }
      return;
    }
    push_down(node, node_size);
    int mid = node_addr + node_size / 2;
    if (target_addr < mid) {
      free_at_op(2 * node, node_size / 2, node_addr, target_addr, size);
    } else {
      free_at_op(2 * node + 1, node_size / 2, mid, target_addr, size);
    }
    push_up(node, node_size);
  }
};

} // namespace sjtu

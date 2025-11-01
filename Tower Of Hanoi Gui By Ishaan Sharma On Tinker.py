import tkinter as tk
from tkinter import ttk, messagebox
import time
import heapq
import sys

class HanoiProblem:
    def __init__(self, num_disks):  # Fixed typo here
        self.start_state = (tuple(range(num_disks, 0, -1)), (), ())
        self.goal_state = ((), (), tuple(range(num_disks, 0, -1)))
        self.num_disks = num_disks

    def is_goal(self, state):
        return state == self.goal_state

    def get_successors(self, state):
        successors = []
        for i in range(3):
            for j in range(3):
                if i != j and state[i]:
                    if not state[j] or state[i][-1] < state[j][-1]:
                        new_state = [list(peg) for peg in state]
                        disk = new_state[i].pop()
                        new_state[j].append(disk)
                        successors.append((tuple(tuple(peg) for peg in new_state), (i, j)))
        return successors

def heuristic(state, num_disks):
    return num_disks - len(state[2])

def rbfs(problem):
    def rbfs_recursive(state, path, f_limit):
        nonlocal nodes_expanded
        nodes_expanded += 1
        if problem.is_goal(state):
            return path, 0

        successors = []
        for successor, move in problem.get_successors(state):
            g = len(path) + 1
            h = heuristic(successor, problem.num_disks)
            f = g + h
            successors.append((f, successor, path + [move]))

        if not successors:
            return None, float('inf')

        while True:
            successors.sort()
            best_f, best_state, best_path = successors[0]
            if best_f > f_limit:
                return None, best_f
            if len(successors) > 1:
                alternative_f = successors[1][0]
            else:
                alternative_f = float('inf')
            result, best_f = rbfs_recursive(best_state, best_path, min(f_limit, alternative_f))
            if result is not None:
                return result, best_f
            successors[0] = (best_f, best_state, best_path)

    nodes_expanded = 0
    result, _ = rbfs_recursive(problem.start_state, [], heuristic(problem.start_state, problem.num_disks))
    return result, nodes_expanded

def a_star(problem):
    heap = []
    initial_h = heuristic(problem.start_state, problem.num_disks)
    heapq.heappush(heap, (initial_h, 0, problem.start_state, []))
    visited = set()
    nodes_expanded = 0

    while heap:
        _, cost, state, path = heapq.heappop(heap)
        if state in visited:
            continue
        visited.add(state)
        nodes_expanded += 1

        if problem.is_goal(state):
            return path, nodes_expanded

        for successor, move in problem.get_successors(state):
            if successor not in visited:
                new_cost = cost + 1
                h = heuristic(successor, problem.num_disks)
                heapq.heappush(heap, (new_cost + h, new_cost, successor, path + [move]))

    return None, nodes_expanded

class HanoiGUI:
    def __init__(self):  # Fixed typo here
        self.root = tk.Tk()
        self.root.title("Tower of Hanoi - RBFS vs A*")
        self.root.geometry("1200x700")

        # Disk number input
        self.input_frame = ttk.Frame(self.root)
        self.input_frame.pack(pady=10)

        ttk.Label(self.input_frame, text="Number of Disks:").pack(side=tk.LEFT)
        self.disk_entry = ttk.Entry(self.input_frame, width=5)
        self.disk_entry.pack(side=tk.LEFT, padx=5)
        self.disk_entry.insert(0, "3")

        # Algorithm visualization frames
        self.vis_frame = ttk.Frame(self.root)
        self.vis_frame.pack(pady=10)

        # RBFS Frame
        self.rbfs_frame = ttk.LabelFrame(self.vis_frame, text="RBFS Solution")
        self.rbfs_frame.pack(side=tk.LEFT, padx=20)
        self.canvas_rbfs = tk.Canvas(self.rbfs_frame, width=500, height=300, bg='white')
        self.canvas_rbfs.pack(padx=10, pady=10)

        # A* Frame
        self.astar_frame = ttk.LabelFrame(self.vis_frame, text="A* Solution")
        self.astar_frame.pack(side=tk.RIGHT, padx=20)
        self.canvas_astar = tk.Canvas(self.astar_frame, width=500, height=300, bg='white')
        self.canvas_astar.pack(padx=10, pady=10)

        # Controls
        self.control_frame = ttk.Frame(self.root)
        self.control_frame.pack(pady=10)

        self.start_btn = ttk.Button(self.control_frame, text="Start Simulation", command=self.start_simulation)
        self.start_btn.pack(side=tk.LEFT, padx=5)

        self.reset_btn = ttk.Button(self.control_frame, text="Reset", command=self.reset)
        self.reset_btn.pack(side=tk.LEFT, padx=5)

        self.speed_scale = ttk.Scale(self.control_frame, from_=100, to=1000, orient=tk.HORIZONTAL)
        self.speed_scale.set(500)
        self.speed_scale.pack(side=tk.LEFT, padx=10)
        ttk.Label(self.control_frame, text="Speed (ms):").pack(side=tk.LEFT)

        # Statistics
        self.stats_frame = ttk.Frame(self.root)
        self.stats_frame.pack(pady=10)

        self.rbfs_stats = ttk.Label(self.stats_frame, text="RBFS Stats: Not run yet", justify=tk.LEFT)
        self.rbfs_stats.pack(side=tk.LEFT, padx=20)

        self.astar_stats = ttk.Label(self.stats_frame, text="A* Stats: Not run yet", justify=tk.LEFT)
        self.astar_stats.pack(side=tk.LEFT, padx=20)

        self.reset()

    def draw_state(self, canvas, state):
        canvas.delete("all")
        peg_width = 10
        disk_height = 20
        peg_positions = [125, 250, 375]

        # Draw pegs
        for x in peg_positions:
            canvas.create_rectangle(x - peg_width // 2, 50, x + peg_width // 2, 250, fill='brown')

        # Draw base
        canvas.create_rectangle(50, 250, 450, 260, fill='brown')

        # Draw disks
        color_step = 255 // max(1, self.num_disks)
        for peg_idx, peg in enumerate(state):
            x = peg_positions[peg_idx]
            y = 250
            for disk_size in peg:
                width = 20 + disk_size * 20
                color = f'#{min(255, disk_size * color_step):02x}{min(255, 150):02x}{min(255, 255 - disk_size * color_step):02x}'
                canvas.create_rectangle(x - width // 2, y - disk_height, x + width // 2, y, fill=color, outline='black')
                y -= disk_height

    def start_simulation(self):
        try:
            self.num_disks = int(self.disk_entry.get())
            if self.num_disks < 1 or self.num_disks > 8:
                messagebox.showerror("Error", "Please enter a number between 1 and 8")
                return
        except ValueError:
            messagebox.showerror("Error", "Please enter a valid number")
            return

        self.problem = HanoiProblem(self.num_disks)
        self.reset_visualization()

        try:
            start_time = time.time()
            rbfs_path, rbfs_nodes = rbfs(self.problem)
            rbfs_time = time.time() - start_time

            start_time = time.time()
            astar_path, astar_nodes = a_star(self.problem)
            astar_time = time.time() - start_time
        except RecursionError:
            messagebox.showerror("Error", "Recursion depth exceeded. Try with fewer disks.")
            return

        self.rbfs_moves = rbfs_path if rbfs_path else []
        self.astar_moves = astar_path if astar_path else []
        self.current_step = 0

        self.rbfs_stats.config(text=f"RBFS Stats:\nMoves: {len(self.rbfs_moves)}\nNodes Expanded: {rbfs_nodes}\nTime: {rbfs_time:.3f}s")
        self.astar_stats.config(text=f"A* Stats:\nMoves: {len(self.astar_moves)}\nNodes Expanded: {astar_nodes}\nTime: {astar_time:.3f}s")

        self.rbfs_state = self.problem.start_state
        self.astar_state = self.problem.start_state
        
        if self.rbfs_moves or self.astar_moves:
            self.animate_step()

    def animate_step(self):
        if self.current_step < max(len(self.rbfs_moves), len(self.astar_moves)):
            if self.current_step < len(self.rbfs_moves):
                move = self.rbfs_moves[self.current_step]
                self.rbfs_state = self.apply_move(self.rbfs_state, move)
                self.draw_state(self.canvas_rbfs, self.rbfs_state)

            if self.current_step < len(self.astar_moves):
                move = self.astar_moves[self.current_step]
                self.astar_state = self.apply_move(self.astar_state, move)
                self.draw_state(self.canvas_astar, self.astar_state)

            self.current_step += 1
            self.root.after(int(self.speed_scale.get()), self.animate_step)

    def apply_move(self, state, move):
        state = [list(peg) for peg in state]
        from_peg, to_peg = move
        disk = state[from_peg].pop()
        state[to_peg].append(disk)
        return tuple(tuple(peg) for peg in state)

    def reset_visualization(self):
        self.draw_state(self.canvas_rbfs, self.problem.start_state)
        self.draw_state(self.canvas_astar, self.problem.start_state)

    def reset(self):
        self.current_step = 0
        self.rbfs_moves = []
        self.astar_moves = []
        try:
            self.num_disks = int(self.disk_entry.get())
            if self.num_disks < 1 or self.num_disks > 8:
                self.num_disks = 3
                self.disk_entry.delete(0, tk.END)
                self.disk_entry.insert(0, "3")
        except ValueError:
            self.num_disks = 3
            self.disk_entry.delete(0, tk.END)
            self.disk_entry.insert(0, "3")

        self.problem = HanoiProblem(self.num_disks)
        self.reset_visualization()
        self.rbfs_stats.config(text="RBFS Stats: Not run yet")
        self.astar_stats.config(text="A* Stats: Not run yet")

    def run(self):
        self.root.mainloop()

if __name__ == "__main__":  # Fixed typo here
    hanoi_gui = HanoiGUI()
    hanoi_gui.run()

import tkinter as tk
from tkinter import ttk, messagebox
import time
import heapq

# Define the problem
class HanoiProblem:
    def __init__(self, num_disks):
        self.num_disks = num_disks
        self.start_state = (tuple(range(num_disks, 0, -1)), (), ())
        self.goal_state = ((), (), tuple(range(num_disks, 0, -1)))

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

def a_star_algorithm(problem):
    heap = []
    heapq.heappush(heap, (heuristic(problem.start_state, problem.num_disks), 0, problem.start_state, []))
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

# GUI Simulator
class HanoiSimulator:
    def __init__(self):
        self.root = tk.Tk()
        self.root.title("Tower of Hanoi - A* Search")
        self.root.geometry("600x600")
        self.build_gui()
        self.reset_simulation()
        self.root.mainloop()

    def build_gui(self):
        # Disk entry
        control_frame = ttk.Frame(self.root)
        control_frame.pack(pady=10)

        ttk.Label(control_frame, text="Number of Disks (1-8):").pack(side=tk.LEFT)
        self.disk_entry = ttk.Entry(control_frame, width=5)
        self.disk_entry.insert(0, "3")
        self.disk_entry.pack(side=tk.LEFT, padx=5)

        self.start_button = ttk.Button(control_frame, text="Start", command=self.start_simulation)
        self.start_button.pack(side=tk.LEFT, padx=5)

        self.reset_button = ttk.Button(control_frame, text="Reset", command=self.reset_simulation)
        self.reset_button.pack(side=tk.LEFT, padx=5)

        ttk.Label(control_frame, text="Speed (ms):").pack(side=tk.LEFT, padx=(20, 0))
        self.speed_scale = ttk.Scale(control_frame, from_=100, to=1000, orient=tk.HORIZONTAL)
        self.speed_scale.set(500)
        self.speed_scale.pack(side=tk.LEFT)

        # Canvas
        self.canvas = tk.Canvas(self.root, width=500, height=300, bg="white")
        self.canvas.pack(pady=20)

        # Stats
        self.stats_label = ttk.Label(self.root, text="Algorithm Stats: Not run yet", justify=tk.LEFT)
        self.stats_label.pack()

    def reset_simulation(self):
        try:
            self.num_disks = int(self.disk_entry.get())
            if not 1 <= self.num_disks <= 8:
                raise ValueError
        except ValueError:
            self.num_disks = 3
            self.disk_entry.delete(0, tk.END)
            self.disk_entry.insert(0, "3")

        self.problem = HanoiProblem(self.num_disks)
        self.current_state = self.problem.start_state
        self.moves = []
        self.step_index = 0
        self.draw_state(self.current_state)
        self.stats_label.config(text="Algorithm Stats: Not run yet")

    def start_simulation(self):
        self.reset_simulation()
        start_time = time.time()
        self.moves, nodes_expanded = a_star_algorithm(self.problem)
        elapsed_time = time.time() - start_time

        if self.moves is None:
            messagebox.showerror("Error", "No solution found.")
            return

        self.step_index = 0
        self.stats_label.config(
            text=f"Moves: {len(self.moves)}\nNodes Expanded: {nodes_expanded}\nTime: {elapsed_time:.3f}s"
        )
        self.animate_solution()

    def animate_solution(self):
        if self.step_index < len(self.moves):
            move = self.moves[self.step_index]
            self.current_state = self.apply_move(self.current_state, move)
            self.draw_state(self.current_state)
            self.step_index += 1
            self.root.after(int(self.speed_scale.get()), self.animate_solution)

    def apply_move(self, state, move):
        state = [list(peg) for peg in state]
        from_peg, to_peg = move
        disk = state[from_peg].pop()
        state[to_peg].append(disk)
        return tuple(tuple(peg) for peg in state)

    def draw_state(self, state):
        self.canvas.delete("all")
        peg_x_positions = [125, 250, 375]
        peg_width = 10
        disk_height = 20

        # Draw pegs
        for x in peg_x_positions:
            self.canvas.create_rectangle(x - peg_width // 2, 50, x + peg_width // 2, 250, fill='brown')
        self.canvas.create_rectangle(50, 250, 450, 260, fill='brown')

        # Draw disks
        color_step = 255 // max(1, self.num_disks)
        for peg_index, peg in enumerate(state):
            x = peg_x_positions[peg_index]
            y = 250
            for disk in peg:
                width = 20 + disk * 20
                red = min(255, disk * color_step)
                blue = min(255, 255 - disk * color_step)
                color = f'#{red:02x}a0{blue:02x}'
                self.canvas.create_rectangle(x - width // 2, y - disk_height, x + width // 2, y,
                                             fill=color, outline='black')
                y -= disk_height

if __name__ == "__main__":
    HanoiSimulator()

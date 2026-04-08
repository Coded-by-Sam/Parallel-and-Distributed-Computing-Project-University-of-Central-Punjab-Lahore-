
from mpi4py import MPI
import random

comm = MPI.COMM_WORLD
rank = comm.Get_rank()
size = comm.Get_size()

NUM_ITEMS = 500
NUM_USERS = 1000

# Simulate partial user-item processing per client
def simulate_user_scores():
    return [random.uniform(0.0, 1.0) for _ in range(NUM_ITEMS)]

if rank != 0:
    local_scores = simulate_user_scores()
    print(f"Client {rank}: local scores computed")
else:
    local_scores = None

# Gather scores at server
all_scores = comm.gather(local_scores, root=0)

if rank == 0:
    final_scores = [0.0] * NUM_ITEMS
    for user_scores in all_scores[1:]:  # skip rank 0
        for i in range(NUM_ITEMS):
            final_scores[i] += user_scores[i]
    print("Server: aggregated recommendation scores for all items.")

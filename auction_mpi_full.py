
from mpi4py import MPI

comm = MPI.COMM_WORLD
rank = comm.Get_rank()
size = comm.Get_size()

auction_item = {
    'id': 'auction123',
    'current_bid': 0.0,
    'winner': -1
}

# Step 1: Scatter unique starting bids to each client
if rank == 0:
    print("Auction Server Started with", size - 1, "clients")
    bids = [100 + i * 50 for i in range(size)]  # dummy values
else:
    bids = None

recv_bid = comm.scatter(bids, root=0)

# Step 2: Each client adds random increment to their bid
import random
my_bid = recv_bid + random.uniform(0, 100)
comm.send({'client_id': rank, 'amount': my_bid}, dest=0, tag=1)

# Step 3: Server receives all bids and finds the max bid
if rank == 0:
    all_bids = []
    for i in range(1, size):
        bid = comm.recv(source=i, tag=1)
        all_bids.append(bid)
        if bid['amount'] > auction_item['current_bid']:
            auction_item['current_bid'] = bid['amount']
            auction_item['winner'] = bid['client_id']
    print("All received bids:", all_bids)
    print("Winning bid:", auction_item)

# Step 4: Broadcast auction result to all clients
auction_item = comm.bcast(auction_item, root=0)

# Step 5: Reduce operation to get sum of all bids (optional analytic)
total_bids = comm.reduce(my_bid, op=MPI.SUM, root=0)

# Step 6: Gather all individual bids to server
all_bids = comm.gather(my_bid, root=0)

# Final prints
if rank != 0:
    print(f"Client {rank}: my bid = {my_bid}, received winner info = {auction_item}")
if rank == 0:
    print(f"Total of all bids (reduce): {total_bids}")
    print(f"All bids gathered: {all_bids}")

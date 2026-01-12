#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/moduleparam.h>
#include <linux/string.h>

#define MAX_REQUEST 100

MODULE_LICENSE("GPL");
MODULE_AUTHOR("tika");
MODULE_DESCRIPTION("Disk Scheduling Algorithms Kernel Module");

/* MODULE PARAMETERS */

static int start = 0;
static int diskSize = 200;
static int direction = 1;
static char *requests = NULL;

module_param(start, int, 0444);
module_param(diskSize, int, 0444);
module_param(direction, int, 0444);
module_param(requests, charp, 0444);

static int abs_val(int x) {
	return x < 0 ? -x : x; 
}

static void sort_asc(int arr[], int n) {
	int i, j, tmp; 
	for (i = 0; i < n; i++) {
		for (j = i+1; j < n; j++) {
			if (arr[i] > arr[j]) {
				tmp = arr[i];
				arr[i] = arr[j]; 
				arr[j] = tmp; 
			}
		}
	}
}

static void sort_desc(int arr[], int n) {
	int i, j, tmp; 
	for (i = 0; i < n; i++) {
		for (j = i+1; j < n; j++) {
			if (arr[i] < arr[j]) {
				tmp = arr[i]; 
				arr[i] = arr[j];
				arr[j] = tmp;
			}
		}
	}
}

/*FCFS*/

static int fcfs(int start, int req[], int n) {
	int total = 0, curr = start, i;
	printk(KERN_INFO "FCFS:\n");
	 
	for (i = 0; i < n; i++) {
		int move = abs_val(req[i] - curr);
		printk(KERN_INFO "%d -> %d (move %d)\n", curr, req[i], move);
		total += move; 
		curr = req[i];
	}
	return total;
}

/*SSTF*/
static int sstf(int start, int req[], int n) {
	int visited[MAX_REQUEST] = {0}; 
	int total = 0, curr = start; 
	int i, count; 

	printk(KERN_INFO "SSTF:\n");

	for (count = 0; count < n; count++) {
		int min = 1e9, idx = -1; 

		for (i = 0; i < n; i++) {
			if(!visited[i] && abs_val(req[i] - curr) < min) {
				min = abs_val(req[i] - curr); 
				idx = i; 
			}
		}

		visited[idx] = 1; 
		printk(KERN_INFO "%d -> %d (move %d)\n", curr, req[idx], min); 
		total += min; 
		curr = req[idx]; 
	}
	return total;
}

/*SCAN*/

static int scan(int start, int req[], int n) {
	int left[MAX_REQUEST], right[MAX_REQUEST]; 
	int l = 0, r = 0, i; 
	int curr = start, total = 0; 

	for (i = 0; i < n; i++) {
		if (req[i] < start) left[l++] = req[i]; 
		else right[r++] = req[i]; 
	}

	sort_asc(right, r);
	sort_desc(left, l); 

	printk(KERN_INFO "SCAN:\n"); 

	if(direction) {
		for (i = 0; i < r; i++) {
			int move = abs_val(right[i] - curr);
			printk(KERN_INFO "%d -> %d (move %d)\n", curr, right[i], move);
			total += move;
			curr = right[i];
		}

		int move = abs_val((diskSize - 1) - curr);
		printk(KERN_INFO "%d -> %d (move %d)\n", curr, diskSize - 1, move);
		total += move;
		curr = diskSize - 1;

		for (i = 0; i < l; i++) {
			move = abs_val(left[i] - curr); 
			printk(KERN_INFO "%d -> %d (move %d)\n", curr, left[i], move); 
			total += move; 
			curr = left[i]; 
		}
	}else {
		for (i = 0; i < l; i++) {
			int move = abs_val(left[i] - curr);
			printk(KERN_INFO "%d -> %d (move %d)\n", curr, left[i], move); 
			total += move; 
			curr = left[i]; 
		}

		int move = abs_val(curr);
		printk(KERN_INFO "%d -> %d (move %d)\n", curr, 0, move);
		total += move;
		curr = 0;

		for (i = 0; i < r; i++) {
			move = abs_val(right[i] - curr);
			printk(KERN_INFO "%d -> %d (move %d)\n", curr, right[i], move); 
			total += move; 
			curr = right[i];
		}
	}
	return total; 
} 


/*C SCAN*/
static int cscan(int start, int req[], int n) {
	int left[MAX_REQUEST], right[MAX_REQUEST]; 
	int l = 0, r = 0, i;
	int curr = start, total = 0;

	for (i = 0; i < n; i++) {
		if (req[i] < start) left[l++] = req[i]; 
		else right[r++] = req[i];
	}

	sort_asc(left, l); 
	sort_asc(right, r); 

	printk(KERN_INFO "C - SCAN:\n"); 

	if (direction) {
		for (i = 0; i < r; i++) {
			int move = abs_val(right[i] - curr); 
			printk(KERN_INFO "%d -> %d (move %d)\n", curr, right[i], move); 
			total += move; 
			curr = right[i];
		}

		if (curr != diskSize - 1) {
			int move = abs_val((diskSize - 1) - curr); 
			printk(KERN_INFO "%d -> %d (move %d)\n", curr, diskSize - 1, move); 
			total += move; 
			curr = diskSize-1; 
		} 
		
		printk(KERN_INFO "%d -> %d (move %d)\n", diskSize - 1, 0, diskSize - 1); 
		total += diskSize - 1; 
		curr = 0; 

		for (i = 0; i < l; i++) {
			int move = abs_val(left[i] - curr); 
			printk(KERN_INFO "%d -> %d (move %d)\n", curr, left[i], move); 
			total += move; 
			curr = left[i]; 
		}

	}else {
		for (i = l-1; i >= 0; i--) {
			int move = abs_val(left[i] - curr); 
			printk(KERN_INFO "%d -> %d (MOVE %d)\n", curr, left[i], move); 
			total += move; 
			curr = left[i]; 
		}

		if (curr != 0) {
			int move = abs_val(curr); 
			printk(KERN_INFO "%d -> %d (move %d)\n", curr, 0, move); 
			total += move; 
			curr = 0;
		}

		printk(KERN_INFO "%d -> %d (move %d)\n", 0, diskSize - 1, diskSize - 1); 
		total += diskSize - 1; 
		curr = diskSize - 1; 

		for (l = r-1; i >= 0; i--) {
			int move = abs_val(right[i] - curr); 
			printk(KERN_INFO "%d -> %d (move %d)\n", curr, right[i], move); 
			total += move; 
			curr = right[i]; 
		}
	}

	return total; 
}

static int parse_requests(char *str, int arr[]){
	int count = 0; 
	char *token; 

	while ((token = strsep(&str, ",")) != NULL) {
		if (*token == '\0') continue; 
		arr[count++] = simple_strtol(token, NULL, 10); 

	}
	return count; 
}


static int __init aol_disk_scheduling_init(void) {
	int req[MAX_REQUEST], n; 

	printk(KERN_INFO "\n == DISK SCHEDULING KERNEL MODULE ===\n"); 

	if (!requests) {
		printk(KERN_ERR "No requests provided");
		return -EINVAL;  
	} 

	n = parse_requests(requests, req); 

	printk(KERN_INFO "start = %d, DiskSize = %d, Direction = %d\n\n", start, diskSize, direction); 

	printk(KERN_INFO "FCFS total = %d\n\n", fcfs(start, req, n)); 
	printk(KERN_INFO "SSTF total = %d\n\n", sstf(start, req, n)); 
	printk(KERN_INFO "SCAN total = %d\n\n", scan(start, req, n)); 
	printk(KERN_INFO "C-SCAN total = %d\n\n", cscan(start, req, n)); 

	return 0; 

}

static void __exit aol_disk_scheduling_exit(void) {
	printk(KERN_INFO "DISK SCHEDULING MODULE REMOVED\n");
}

module_init(aol_disk_scheduling_init);
module_exit(aol_disk_scheduling_exit);

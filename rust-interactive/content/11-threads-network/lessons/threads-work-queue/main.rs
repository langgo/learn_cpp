use std::{sync::{Arc,Mutex,mpsc},thread};
fn receive_jobs(queue: &Mutex<mpsc::Receiver<u32>>) -> Vec<u32> {
    let mut jobs = Vec::new();
    loop {
        let received = {
            let guard = queue.lock().unwrap();
            guard.recv()
        };
        match received {
            Ok(job) => jobs.push(job),
            Err(_) => return jobs,
        }
    }
}
fn main(){
    let (sender, receiver) = mpsc::channel();
    for id in [3, 8, 5] {
        sender.send(id).unwrap();
    }
    drop(sender);

    let queue = Arc::new(Mutex::new(receiver));
    let other = Arc::clone(&queue);
    let first = thread::spawn(move || receive_jobs(&queue));
    let second = thread::spawn(move || receive_jobs(&other));
    let first_result=first.join();let second_result=second.join();
    let mut jobs=first_result.expect("first worker failed after both joins");
    jobs.extend(second_result.expect("second worker failed after both joins"));
    jobs.sort();
    println!("jobs={jobs:?}");
}

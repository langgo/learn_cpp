use std::{sync::Barrier, thread};
fn main() {
    let participants = 2;
    let barrier = Barrier::new(participants);
    let leaders = thread::scope(|scope| {
        let mut handles = Vec::new();
        for _ in 0..participants {
            let barrier = &barrier;
            handles.push(scope.spawn(move || {
                let first = usize::from(barrier.wait().is_leader());
                let second = usize::from(barrier.wait().is_leader());
                (first, second)
            }));
        }
        let mut total = (0, 0);
        let results:Vec<_>=handles.into_iter().map(|handle|handle.join()).collect();
        for result in results {
            let (a,b)=result.expect("participant failed after all joins");
            total.0 += a; total.1 += b;
        }
        total
    });
    println!("每轮leader {} {}", leaders.0, leaders.1);
}

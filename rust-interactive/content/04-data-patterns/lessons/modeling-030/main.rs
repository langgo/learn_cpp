enum Job {
    Remaining(u32),
    Done,
}

fn main() {
    let mut job = Job::Remaining(3);
    while let Job::Remaining(count) = job {
        println!("{}", count);
        job = if count > 1 {
            Job::Remaining(count - 1)
        } else {
            Job::Done
        };
    }
    println!("done");
}

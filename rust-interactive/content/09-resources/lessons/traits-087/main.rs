trait Job {
    fn score(&self) -> u32;
    fn step(self: Box<Self>) -> Box<dyn Job>;
    fn done(self) -> u32
    where
        Self: Sized;
}

struct Task {
    n: u32,
}

impl Job for Task {
    fn score(&self) -> u32 {
        self.n
    }
    fn step(mut self: Box<Self>) -> Box<dyn Job> {
        self.n += 1;
        self
    }
    fn done(self) -> u32 {
        self.n
    }
}

fn main() {
    let mut job: Box<dyn Job> = Box::new(Task { n: 1 });
    job = job.step();
    job = job.step();
    println!("score = {}", job.score());
    let task = Task { n: 7 };
    println!("done = {}", task.done());
}

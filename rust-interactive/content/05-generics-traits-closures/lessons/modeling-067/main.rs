struct Job { updates: u8 }

trait Label {
    fn label(&self) -> &'static str;
}

impl Job {
    fn label(&mut self) -> &'static str {
        self.updates += 1;
        "inherent"
    }
}

impl Label for Job {
    fn label(&self) -> &'static str { "trait" }
}

fn main() {
    let mut job = Job { updates: 0 };
    let a = job.label();
    println!("value={a},updates={}", job.updates);
    let b = (&mut job).label();
    println!("reference={b},updates={}", job.updates);
    let c = Job::label(&mut job);
    println!("qualified={c},updates={}", job.updates);
    let d = Label::label(&job);
    println!("trait_path={d},updates={}", job.updates);
}

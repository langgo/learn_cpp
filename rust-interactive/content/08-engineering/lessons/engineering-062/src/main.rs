fn publish(report: report_new::Report) {
    println!("published={}", report.rows);
}

fn main() {
    let parsed = report_old::Report { rows: 3 };
    publish(report_new::Report { rows: parsed.rows });
}

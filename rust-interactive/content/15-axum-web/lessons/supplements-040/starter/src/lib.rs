use axum::{Json, Router, extract::Path, http::StatusCode, routing::get};
use serde::{Deserialize, Serialize};

#[derive(Clone, Debug, Serialize, Deserialize, PartialEq)]
pub struct Task { pub id: u64, pub title: String, pub done: bool }
#[derive(Deserialize)]
struct NewTask { title: String }
#[derive(Deserialize)]
pub struct Update { pub title: Option<String>, pub done: Option<bool> }

async fn create(Json(input): Json<NewTask>) -> (StatusCode, Json<Task>) {
    // TODO：校验标题，分配真实ID并写共享表，成功应返回201。
    (StatusCode::NOT_IMPLEMENTED, Json(Task { id: 0, title: input.title, done: false }))
}
async fn list() -> Json<Vec<Task>> {
    // TODO：State读取共享表、按ID排序，再用Query的limit限制条数。
    Json(Vec::new())
}
async fn show(Path(_id): Path<u64>) -> StatusCode {
    // TODO：查询共享表，存在则返回JSON，缺失才404。
    StatusCode::NOT_FOUND
}
async fn update(Path(_id): Path<u64>, Json(_input): Json<Update>) -> StatusCode {
    // TODO：先校验候选修改，再提交状态，失败必须保持原标题与done。
    StatusCode::NOT_IMPLEMENTED
}
async fn remove(Path(_id): Path<u64>) -> StatusCode {
    // TODO：真正移除记录，成功204，缺失404。
    StatusCode::NOT_FOUND
}
pub fn app() -> Router {
    // TODO：with_state传入Arc<Mutex<任务表>>，每次app构造创建独立内存表。
    Router::new().route("/tasks", get(list).post(create))
        .route("/tasks/{id}", get(show).patch(update).delete(remove))
}

# E1
**Question:** How does the integration step size affect the position error of Euler odometry compared with exact-arc integration?
**Prediction:** Reducing the integration step size using Euler integration reduces the error between Euler integration endpoint and exact-arc integration endpoint, when the total motion remains the same over the course of all integration steps. E.g. When one motion is divided into one step, the error is relatively big, but as we begin to divide that same motion into smaller and smaller steps, the error begins to reduce. When time step is infinitely small, the path of the points connected together perfectly resembles a true arc. Therefore Euler integration is discretization of continuous motion.
**Setup:** 
- Constant total motion - distance: pi/2; rotation: pi/2
- Starting pose: (0, 0, 0)
- Number of steps: [1, 2, 4, 8, 16, 32]
**Measurement:** Position error of Euler and exact-arc endpoint after N steps.
**Results:**

| steps | position_error [m] | euler_x [m]       | euler_y [m]        | exact_arc_x [m] | exact_arc_y [m] |
|------:|--------------:|---------------:|---------------:|------------:|------------:|
| 1     | 1.15143755657 | 1.57079632679  | 0              | 1           | 1           |
| 2     | 0.560197089618 | 1.34075853067  | 0.55536036727   | 1           | 1           |
| 4     | 0.278277360834 | 1.18346534182  | 0.790766260123  | 1           | 1           |
| 8     | 0.138914510889 | 1.09495994231  | 0.898610401461  | 1           | 1           |
| 16    | 0.0694293411927| 1.0482840657   | 0.950109295273  | 1           | 1           |
| 32    | 0.0347111846432| 1.02434288693  | 0.975255501714  | 1           | 1           |

**Conclusion:** Experiment confirms that position error between euler integration and exact-arc integration lowers as number of steps is rising. Data does not establish the same error trend for every trajectory. Data is the analytical reference and does not perfectly simulate the real world robot where wheel slip or encoder noise.
